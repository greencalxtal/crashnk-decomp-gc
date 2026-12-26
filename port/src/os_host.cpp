// port/src/os_host.cpp - the part of the Dolphin OS the engine boot calls.
//
// shortcut: one thread and no scheduler, enough to build the engine objects;
// OSCreateThread stays a trap stub until the port maps it to host threads, when
// a stage really runs a second thread.
#include "port_stub.h"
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

extern "C" igS32 OSGetSemaphoreCount(OSSemaphore* sem)
{
    return sem->count;
}

// Both return the count before the call.
extern "C" igS32 OSSignalSemaphore(OSSemaphore* sem)
{
    return sem->count++;
}

extern "C" igS32 OSTryWaitSemaphore(OSSemaphore* sem)
{
    igS32 count = sem->count;
    if (count > 0)
        sem->count = count - 1;
    return count;
}

// With one thread nobody can signal it: waiting on an empty one is a deadlock.
extern "C" igS32 OSWaitSemaphore(OSSemaphore* sem)
{
    if (sem->count <= 0)
        port_trap("OSWaitSemaphore (deadlock: count 0, one thread)", __builtin_return_address(0));
    return OSTryWaitSemaphore(sem);
}
