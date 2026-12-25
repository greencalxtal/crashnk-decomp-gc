// Dolphin SDK: OSMutex, retail .text 0x8017FA90..0x8017FCDC.
// Source: doldecomp/mkdd libs/dolphin/os (CC0), adapted to the Crash Nitro Kart image.
// Build: mwcc GC/1.2.5n with the SDK flag set in docs/SDK_TRANSFER.md.
#include <dolphin/os.h>
#include <dolphin/os/OSPriv.h>

extern "C" {
void __OSPromoteThread(OSThread* thread, OSPriority priority);
OSPriority __OSGetEffectivePriority(OSThread* thread);
}

#define PushTail(queue, mutex, link)                                                               \
  do {                                                                                             \
    OSMutex* __prev;                                                                               \
                                                                                                   \
    __prev = (queue)->tail;                                                                        \
    if (__prev == NULL)                                                                            \
      (queue)->head = (mutex);                                                                     \
    else                                                                                           \
      __prev->link.next = (mutex);                                                                 \
    (mutex)->link.prev = __prev;                                                                   \
    (mutex)->link.next = NULL;                                                                     \
    (queue)->tail = (mutex);                                                                       \
  } while (0)

#define PopHead(queue, mutex, link)                                                                \
  do {                                                                                             \
    OSMutex* __next;                                                                               \
                                                                                                   \
    (mutex) = (queue)->head;                                                                       \
    __next = (mutex)->link.next;                                                                   \
    if (__next == NULL)                                                                            \
      (queue)->tail = NULL;                                                                        \
    else                                                                                           \
      __next->link.prev = NULL;                                                                    \
    (queue)->head = __next;                                                                        \
  } while (0)

#define PopItem(queue, mutex, link)                                                                \
  do {                                                                                             \
    OSMutex* __next;                                                                               \
    OSMutex* __prev;                                                                               \
                                                                                                   \
    __next = (mutex)->link.next;                                                                   \
    __prev = (mutex)->link.prev;                                                                   \
                                                                                                   \
    if (__next == NULL)                                                                            \
      (queue)->tail = __prev;                                                                      \
    else                                                                                           \
      __next->link.prev = __prev;                                                                  \
                                                                                                   \
    if (__prev == NULL)                                                                            \
      (queue)->head = __next;                                                                      \
    else                                                                                           \
      __prev->link.next = __next;                                                                  \
  } while (0)

extern "C" {

void OSInitMutex(OSMutex* mutex) {
  OSInitThreadQueue(&mutex->queue);
  mutex->thread = 0;
  mutex->count = 0;
}

void OSLockMutex(OSMutex* mutex) {
  BOOL enabled = OSDisableInterrupts();
  OSThread* currentThread = OSGetCurrentThread();
  OSThread* ownerThread;

  while (TRUE) {
    ownerThread = ((OSMutex*)mutex)->thread;
    if (ownerThread == 0) {
      mutex->thread = currentThread;
      mutex->count++;
      PushTail(&currentThread->queueMutex, mutex, link);
      break;
    } else if (ownerThread == currentThread) {
      mutex->count++;
      break;
    } else {
      currentThread->mutex = mutex;
      __OSPromoteThread(mutex->thread, currentThread->priority);
      OSSleepThread(&mutex->queue);
      currentThread->mutex = 0;
    }
  }
  OSRestoreInterrupts(enabled);
}

void OSUnlockMutex(OSMutex* mutex) {
  BOOL enabled = OSDisableInterrupts();
  OSThread* currentThread = OSGetCurrentThread();

  if (mutex->thread == currentThread && --mutex->count == 0) {
    PopItem(&currentThread->queueMutex, mutex, link);
    mutex->thread = NULL;
    if (currentThread->priority < currentThread->base) {
      currentThread->priority = __OSGetEffectivePriority(currentThread);
    }

    OSWakeupThread(&mutex->queue);
  }
  OSRestoreInterrupts(enabled);
}

void __OSUnlockAllMutex(OSThread* thread) {
  OSMutex* mutex;

  while (thread->queueMutex.head) {
    PopHead(&thread->queueMutex, mutex, link);
    mutex->count = 0;
    mutex->thread = NULL;
    OSWakeupThread(&mutex->queue);
  }
}

}
