// igGamecubeThread: stack allocation, adoption of the running thread, and the
// manager's join. .text 0x8003DD60-0x8003DF50.
#include "ig/ig_gamecube_thread.h"

extern "C" {
OSThread* OSGetCurrentThread();
void* fn_8005A688(void* self, igU32 size, igU32 align);
void fn_8005A814(void* self, void* block);
}

extern "C" void fn_8003DD60(igGamecubeThread* self) {
    self->_stack = fn_8005A688(self, self->_stackSize, self->getStackAlignment());
    self->_semaphore->setInitialCount(0);
}

extern "C" void fn_8003DDC8(igGamecubeThread* self) {
    self->_externalThread = OSGetCurrentThread();
    self->_thread = *OSGetCurrentThread();
    fn_8005A814(self, self->_stack);
    self->_stack = 0;
}

extern "C" igResult fn_8003DEDC(void* manager, igGamecubeThread* thread) {
    thread->_semaphore->lock(1);
    thread->_semaphore->signal();
    return lbl_802339D8;
}
