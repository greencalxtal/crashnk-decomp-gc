// port/src/os_host.cpp - the part of the Dolphin OS the engine boot calls.
//
// shortcut: one thread and no scheduler, enough to build the engine objects;
// OSCreateThread stays a trap stub until the port maps threads to host
// threads, when a stage really runs a second one.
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

extern "C" igS32 OSWaitSemaphore(OSSemaphore* sem)
{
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

// Alarms fire only while the one thread is suspended waiting for them, which
// is all igGamecubeThread's sleep needs.
extern "C" igU64 OSGetTime();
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
        if (ns > 0) {
            timespec wait = {(time_t)(ns / 1000000000), (long)(ns % 1000000000)};
            nanosleep(&wait, 0);
            continue; // OSGetTime decides, also after an early wake-up
        }
        s_alarms = alarm->next;
        ((void (*)(OSAlarm*))alarm->handler)(alarm);
    }
    return before;
}
