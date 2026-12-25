// igGamecubeThread: sleep, exit, yield and cancel. .text 0x8003DF74-0x8003E288.
#include "ig/ig_gamecube_thread.h"

extern "C" {
OSThread* OSGetCurrentThread();
void OSCreateAlarm(OSAlarm* alarm);
void OSSetAlarm(OSAlarm* alarm, igS64 tick, void (*handler)(OSAlarm*));
igS32 OSSuspendThread(OSThread* thread);
int OSSetThreadPriority(OSThread* thread, igS32 priority);
void OSExitThread(void* value);
void OSYieldThread();
void OSCancelThread(OSThread* thread);
int OSDisableInterrupts();
int OSRestoreInterrupts(int level);
igS32 OSDisableScheduler();
igS32 OSEnableScheduler();
void fn_8003DF50(OSAlarm* alarm);  // resumes the thread in the low word of start
}

#define OS_BUS_CLOCK (*(igU32*)0x800000F8)

extern "C" igResult fn_8003DF74(igGamecubeThread* self, igU64 nanoseconds) {
    if (nanoseconds == 0)
        return lbl_802339D8;
    OSThread* thread = self->_external ? self->_externalThread : &self->_thread;
    OSCreateAlarm(&self->_alarm);
    OSSetAlarm(&self->_alarm, nanoseconds * (OS_BUS_CLOCK / 4 / 125000) / 8000, fn_8003DF50);
    self->_alarm.start = (igU32)thread;
    OSSuspendThread(thread);
    return lbl_802339D8;
}

static inline void finish(igGamecubeThread* self) {
    lbl_80233C80->remove(self);
    self->_running = 0;
    self->_semaphore->signal();
    self->release();
}

extern "C" void fn_8003E060(igGamecubeThread* self, void* result) {
    self->_result = result;
    OSSetThreadPriority(&self->_thread, 0);
    finish(self);
    OSExitThread(result);
}

extern "C" igResult fn_8003E10C() {
    OSYieldThread();
    return lbl_802339D8;
}

extern "C" void fn_8003E144(igGamecubeThread* self) {
    if (OSGetCurrentThread() == &self->_thread) {
        OSSetThreadPriority(&self->_thread, 0);
        finish(self);
        OSExitThread(0);
    }
    self->_result = 0;
    igU8 enabled = OSDisableInterrupts() != 0;
    OSDisableScheduler();
    finish(self);
    OSEnableScheduler();
    OSRestoreInterrupts(enabled);
    OSCancelThread(&self->_thread);
}
