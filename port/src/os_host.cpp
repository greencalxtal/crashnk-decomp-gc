// port/src/os_host.cpp - the part of the Dolphin OS the engine boot calls.
//
// shortcut: one thread and no scheduler, until real sound output needs the
// second thread (OSCreateThread below).
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <string.h>
#include "../../include/sdk/dolphin/card.h" // the game's own prototypes

#include "ig/ig_gamecube_thread.h"

// The thread running main(), as OSInit leaves it: running, default priority.
extern "C" OSThread* OSGetCurrentThread()
{
    static OSThread thread;
    if (thread.state == 0) {
        thread.state = 2; // OS_THREAD_STATE_RUNNING
        thread.attr = 1;  // OS_THREAD_ATTR_DETACH
        thread.priority = thread.base = 16;
        thread.error = -1;
    }
    return &thread;
}

// OSSemaphore: count, then the queue of waiting threads.
struct OSSemaphore {
    igS32 count;
    OSThreadPair queue;
};

extern "C" void OSInitSemaphore(OSSemaphore* sem, igS32 count)
{
    sem->queue.first = sem->queue.second = 0;
    sem->count = count;
}

// Each of these returns the count before the call, as the SDK does.
extern "C" igS32 OSGetSemaphoreCount(OSSemaphore* sem)
{
    return sem->count;
}

extern "C" igS32 OSTryWaitSemaphore(OSSemaphore* sem)
{
    igS32 count = sem->count;
    if (count > 0)
        sem->count = count - 1;
    return count;
}

extern "C" void port_gx_poll();

extern "C" igS32 OSWaitSemaphore(OSSemaphore* sem)
{
    if (sem->count <= 0)
        port_gx_poll(); // a draw-sync callback may signal it
    if (sem->count <= 0) {
        // Only another thread could signal it: report the deadlock.
        fprintf(stderr, "port: OSWaitSemaphore would block forever (one thread)\n");
        abort();
    }
    return OSTryWaitSemaphore(sem);
}

extern "C" igS32 OSSignalSemaphore(OSSemaphore* sem)
{
    return sem->count++;
}

// OSMutex as the SDK lays it out (24 bytes). With one thread nobody can hold a
// lock another thread waits for, so a contended lock is a deadlock.
// shortcut: no OSThread.queueMutex list, only needed when threads exit holding locks;
// upgrade with the first real second thread.
struct OSMutex {
    OSThreadPair queue; // OSThreadQueue (head, tail), never used here
    OSThread* thread;   // the owner
    igS32 count;        // recursion count
    OSThreadPair link;  // OSMutexLink, unused here
};

extern "C" void OSInitMutex(OSMutex* mutex)
{
    mutex->queue.first = mutex->queue.second = 0;
    mutex->thread = 0;
    mutex->count = 0;
    mutex->link.first = mutex->link.second = 0;
}

extern "C" void OSLockMutex(OSMutex* mutex)
{
    OSThread* self = OSGetCurrentThread();
    if (mutex->thread && mutex->thread != self) {
        fprintf(stderr, "port: OSLockMutex would block forever (one thread)\n");
        abort();
    }
    mutex->thread = self;
    mutex->count++;
}

extern "C" igS32 OSTryLockMutex(OSMutex* mutex)
{
    OSThread* self = OSGetCurrentThread();
    if (mutex->thread && mutex->thread != self)
        return 0;
    mutex->thread = self;
    mutex->count++;
    return 1;
}

extern "C" void OSUnlockMutex(OSMutex* mutex)
{
    if (mutex->thread == OSGetCurrentThread() && --mutex->count == 0)
        mutex->thread = 0;
}

// Alarms fire only while the one thread is suspended waiting for them, which
// is all igGamecubeThread's sleep needs.
extern "C" igU64 OSGetTime();
extern "C" void port_vclock_advance_to(unsigned long long ticks); // gc_replacements.c
static OSAlarm* s_alarms; // by fire time

extern "C" void OSCreateAlarm(OSAlarm* alarm)
{
    alarm->handler = 0;
    alarm->tag = 0;
}

extern "C" void OSSetAlarm(OSAlarm* alarm, igS64 tick, void (*handler)(OSAlarm*))
{
    alarm->handler = (void*)handler;
    alarm->period = 0;
    alarm->fire = (igS64)OSGetTime() + tick;
    OSAlarm** at = &s_alarms;
    while (*at && (*at)->fire <= alarm->fire)
        at = &(*at)->next;
    alarm->next = *at;
    *at = alarm;
}

extern "C" igS32 OSSuspendThread(OSThread* thread)
{
    igS32 before = thread->suspend++;
    while (thread == OSGetCurrentThread() && thread->suspend > 0) {
        OSAlarm* alarm = s_alarms;
        if (!alarm) {
            fprintf(stderr, "port: OSSuspendThread would block forever (one thread, no alarm)\n");
            abort();
        }
        igS64 ns = (alarm->fire - (igS64)OSGetTime()) * 2000 / 81; // 40.5 MHz ticks
        if (ns > 0 && getenv("PORT_VCLOCK")) {
            port_vclock_advance_to((unsigned long long)alarm->fire); // no real wait
        } else if (ns > 0) {
            timespec wait = {(time_t)(ns / 1000000000), (long)(ns % 1000000000)};
            nanosleep(&wait, 0);
            continue; // OSGetTime decides, also after an early wake-up
        }
        s_alarms = alarm->next;
        ((void (*)(OSAlarm*))alarm->handler)(alarm);
    }
    return before;
}

// The only thread the game starts is the sound streamer (fn_1_215128), an endless
// loop with sleeps. 0 is "not created", which igThread reports as a failure.
// shortcut: no second thread, until real sound output needs the streamer.
extern "C" int OSCreateThread(void*, void* (*)(void*), void*, void*, igU32, int, igU16)
{
    return 0;
}

// CRI's threads: never created (above), so these only see the one thread.
extern "C" igS32 OSGetThreadPriority(OSThread* thread) { return thread->base; }
extern "C" igS32 OSSetThreadPriority(OSThread* thread, igS32 priority) { thread->priority = thread->base = priority; return 1; }
extern "C" void OSCancelThread(OSThread*) {}

// Memory card in slot A (channel 0): a RAM card of 2 MB (256 blocks of 8 KB),
// formatted and empty at start. PORT_CARD=none keeps the old no-card behaviour.
// Async calls are accepted at once and their callbacks run at the next frame
// (port_card_poll, from VIWaitForRetrace) or from an alarm when the game waits,
// never inside the call that caused them; the game's state machines expect that.
// shortcut: no card on channel 1, no banner or icon data, no save to disk.
extern "C" void port_card_poll();

namespace {

const s32 kBlockSize = 0x2000;
const s32 kCardBlocks = 256;
const s32 kReservedBlocks = 5; // system area, directory and block table
const u16 kMemSizeMbit = 16;   // 2 MB in megabits, as CARDProbeEx reports it

struct PortCardFile {
    bool used;
    u8 attr;
    CARDStat stat; // fileName and length are the file's name and size
    u8* data;
};
PortCardFile s_card_files[CARD_MAX_FILE];

struct PortCardCall {
    CARDCallback cb;
    s32 chan;
};
const unsigned kCardCalls = 32;
PortCardCall s_card_calls[kCardCalls];
unsigned s_card_head, s_card_tail;
OSAlarm s_card_alarm;
bool s_card_armed;

bool card_present(s32 chan)
{
    static const char* mode = getenv("PORT_CARD");
    return chan == 0 && !(mode && !strcmp(mode, "none"));
}

s32 card_blocks(u32 size)
{
    return (s32)((size + kBlockSize - 1) / kBlockSize);
}

s32 card_free_blocks()
{
    s32 used = kReservedBlocks;
    for (s32 i = 0; i < CARD_MAX_FILE; i++)
        if (s_card_files[i].used)
            used += card_blocks(s_card_files[i].stat.length);
    return kCardBlocks - used;
}

s32 card_find(const char* name)
{
    for (s32 i = 0; i < CARD_MAX_FILE; i++)
        if (s_card_files[i].used && !strncmp(s_card_files[i].stat.fileName, name, CARD_FILENAME_MAX))
            return i;
    return -1;
}

bool card_valid(s32 fileNo)
{
    return fileNo >= 0 && fileNo < CARD_MAX_FILE && s_card_files[fileNo].used;
}

void card_free_file(s32 fileNo)
{
    free(s_card_files[fileNo].data);
    s_card_files[fileNo].data = 0;
    s_card_files[fileNo].used = false;
}

// Queue the callback; the alarm delivers it if the game waits instead of polling.
void card_defer(CARDCallback cb, s32 chan)
{
    if (!cb)
        return;
    if (s_card_tail - s_card_head == kCardCalls) {
        fprintf(stderr, "port: card callback queue full\n");
        abort();
    }
    s_card_calls[s_card_tail++ % kCardCalls] = PortCardCall{cb, chan};
    if (!s_card_armed) {
        s_card_armed = true;
        OSSetAlarm(&s_card_alarm, 0, [](OSAlarm*) { s_card_armed = false; port_card_poll(); });
    }
}

// Read or write one range of an open file; the file is fixed-size.
s32 card_transfer(CARDFileInfo* fileInfo, void* addr, s32 length, s32 offset, bool write)
{
    if (!card_present(fileInfo->chan))
        return CARD_RESULT_NOCARD;
    if (!card_valid(fileInfo->fileNo))
        return CARD_RESULT_NOFILE;
    PortCardFile& file = s_card_files[fileInfo->fileNo];
    if (length < 0 || offset < 0 || (u32)offset + (u32)length > file.stat.length)
        return CARD_RESULT_IOERROR;
    if (write)
        memcpy(file.data + offset, addr, length);
    else
        memcpy(addr, file.data + offset, length);
    return CARD_RESULT_READY;
}

} // namespace

// Runs the callbacks queued by the calls above, in order.
extern "C" void port_card_poll()
{
    while (s_card_head != s_card_tail) {
        PortCardCall call = s_card_calls[s_card_head++ % kCardCalls];
        call.cb(call.chan, CARD_RESULT_READY);
    }
}

extern "C" void CARDInit(void) {}

extern "C" BOOL CARDProbe(s32 chan)
{
    return card_present(chan) ? TRUE : FALSE;
}

extern "C" s32 CARDProbeEx(s32 chan, s32* memSize, s32* sectorSize)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    if (memSize)
        *memSize = kMemSizeMbit;
    if (sectorSize)
        *sectorSize = kBlockSize;
    return CARD_RESULT_READY;
}

extern "C" s32 CARDMountAsync(s32 chan, void*, CARDCallback, CARDCallback attachCallback)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    card_defer(attachCallback, chan);
    return CARD_RESULT_READY;
}

extern "C" s32 CARDUnmount(s32 chan)
{
    return card_present(chan) ? CARD_RESULT_READY : CARD_RESULT_NOCARD;
}

extern "C" s32 CARDCheckAsync(s32 chan, CARDCallback callback)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    card_defer(callback, chan);
    return CARD_RESULT_READY;
}

extern "C" s32 CARDCreateAsync(s32 chan, const char* fileName, u32 size, CARDFileInfo* fileInfo,
                               CARDCallback callback)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    if (strlen(fileName) >= CARD_FILENAME_MAX)
        return CARD_RESULT_NAMETOOLONG;
    if (card_find(fileName) >= 0)
        return CARD_RESULT_EXIST;
    s32 fileNo = 0;
    while (fileNo < CARD_MAX_FILE && s_card_files[fileNo].used)
        fileNo++;
    if (fileNo == CARD_MAX_FILE)
        return CARD_RESULT_LIMIT;
    if (card_blocks(size) > card_free_blocks())
        return CARD_RESULT_INSSPACE;

    PortCardFile& file = s_card_files[fileNo];
    file.data = (u8*)calloc(size ? size : 1, 1);
    if (!file.data)
        return CARD_RESULT_FATAL_ERROR;
    file.used = true;
    file.attr = 0;
    memset(&file.stat, 0, sizeof file.stat);
    strncpy(file.stat.fileName, fileName, CARD_FILENAME_MAX);
    file.stat.length = size;

    fileInfo->chan = chan;
    fileInfo->fileNo = fileNo;
    fileInfo->offset = 0;
    fileInfo->length = (s32)size;
    fileInfo->iBlock = 0;
    card_defer(callback, chan);
    return CARD_RESULT_READY;
}

extern "C" s32 CARDOpen(s32 chan, const char* fileName, CARDFileInfo* fileInfo)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    s32 fileNo = card_find(fileName);
    if (fileNo < 0)
        return CARD_RESULT_NOFILE;
    fileInfo->chan = chan;
    fileInfo->fileNo = fileNo;
    fileInfo->offset = 0;
    fileInfo->length = (s32)s_card_files[fileNo].stat.length;
    fileInfo->iBlock = 0;
    return CARD_RESULT_READY;
}

// The game calls the retail CARDOpen (src/sdk/sdk_8018a5e4.cpp, not built for the port) by its symbols.txt name.
extern "C" s32 fn_8018A864(s32 chan, const char* fileName, CARDFileInfo* fileInfo)
{
    return CARDOpen(chan, fileName, fileInfo);
}

extern "C" s32 CARDClose(CARDFileInfo* fileInfo)
{
    return card_present(fileInfo->chan) ? CARD_RESULT_READY : CARD_RESULT_NOCARD;
}

extern "C" s32 CARDRead(CARDFileInfo* fileInfo, void* addr, s32 length, s32 offset)
{
    return card_transfer(fileInfo, addr, length, offset, false);
}

extern "C" s32 CARDWriteAsync(CARDFileInfo* fileInfo, const void* addr, s32 length, s32 offset,
                              CARDCallback callback)
{
    s32 r = card_transfer(fileInfo, (void*)addr, length, offset, true);
    if (r == CARD_RESULT_READY)
        card_defer(callback, fileInfo->chan);
    return r;
}

extern "C" s32 CARDDeleteAsync(s32 chan, const char* fileName, CARDCallback callback)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    s32 fileNo = card_find(fileName);
    if (fileNo < 0)
        return CARD_RESULT_NOFILE;
    card_free_file(fileNo);
    card_defer(callback, chan);
    return CARD_RESULT_READY;
}

extern "C" s32 CARDFormatAsync(s32 chan, CARDCallback callback)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    for (s32 i = 0; i < CARD_MAX_FILE; i++)
        if (s_card_files[i].used)
            card_free_file(i);
    card_defer(callback, chan);
    return CARD_RESULT_READY;
}

extern "C" s32 CARDFreeBlocks(s32 chan, s32* byteNotUsed, s32* filesNotUsed)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    s32 files = 0;
    for (s32 i = 0; i < CARD_MAX_FILE; i++)
        if (!s_card_files[i].used)
            files++;
    if (byteNotUsed)
        *byteNotUsed = card_free_blocks() * kBlockSize;
    if (filesNotUsed)
        *filesNotUsed = files;
    return CARD_RESULT_READY;
}

extern "C" s32 CARDGetMemSize(s32 chan, u16* size)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    *size = kMemSizeMbit;
    return CARD_RESULT_READY;
}

extern "C" s32 CARDGetSerialNo(s32 chan, u64* serialNo)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    *serialNo = 0x0123456789ABCDEFULL;
    return CARD_RESULT_READY;
}

extern "C" s32 CARDGetStatus(s32 chan, s32 fileNo, CARDStat* stat)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    if (!card_valid(fileNo))
        return CARD_RESULT_NOFILE;
    *stat = s_card_files[fileNo].stat;
    return CARD_RESULT_READY;
}

extern "C" s32 CARDSetStatusAsync(s32 chan, s32 fileNo, CARDStat* stat, CARDCallback callback)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    if (!card_valid(fileNo))
        return CARD_RESULT_NOFILE;
    s_card_files[fileNo].stat = *stat;
    card_defer(callback, chan);
    return CARD_RESULT_READY;
}

extern "C" s32 CARDGetAttributes(s32 chan, s32 fileNo, u8* attr)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    if (!card_valid(fileNo))
        return CARD_RESULT_NOFILE;
    *attr = s_card_files[fileNo].attr;
    return CARD_RESULT_READY;
}

extern "C" s32 CARDSetAttributesAsync(s32 chan, s32 fileNo, u8 attr, CARDCallback callback)
{
    if (!card_present(chan))
        return CARD_RESULT_NOCARD;
    if (!card_valid(fileNo))
        return CARD_RESULT_NOFILE;
    s_card_files[fileNo].attr = attr;
    card_defer(callback, chan);
    return CARD_RESULT_READY;
}

extern "C" s32 CARDGetResultCode(s32 chan)
{
    return card_present(chan) ? CARD_RESULT_READY : CARD_RESULT_NOCARD;
}
