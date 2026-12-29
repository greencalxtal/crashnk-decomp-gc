// port/src/os_host.cpp - the part of the Dolphin OS the engine boot calls.
//
// shortcut: one thread and no scheduler, until real sound output needs the
// second thread (OSCreateThread below).
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

// No memory card: nothing to probe, every operation reports CARD_RESULT_NOCARD.
#define PORT_NOCARD(name) extern "C" int name() { return -3; }
extern "C" void CARDInit() {}
extern "C" int CARDProbe() { return 0; }
PORT_NOCARD(CARDProbeEx) PORT_NOCARD(CARDMountAsync) PORT_NOCARD(CARDUnmount)
PORT_NOCARD(CARDCheckAsync) PORT_NOCARD(CARDClose) PORT_NOCARD(CARDCreateAsync)
PORT_NOCARD(CARDDeleteAsync) PORT_NOCARD(CARDFormatAsync) PORT_NOCARD(CARDFreeBlocks)
PORT_NOCARD(CARDGetAttributes) PORT_NOCARD(CARDGetMemSize) PORT_NOCARD(CARDGetSerialNo)
PORT_NOCARD(CARDGetStatus) PORT_NOCARD(CARDSetAttributesAsync) PORT_NOCARD(CARDSetStatusAsync)
PORT_NOCARD(CARDWriteAsync) PORT_NOCARD(CARDOpen) PORT_NOCARD(CARDRead) PORT_NOCARD(CARDGetResultCode)
