// igGamecubeThread: stack allocation and adoption of the running thread. .text 0x8003DD60-0x8003DEDC.
// fn_8003DEDC is a unit of its own: mwcc emits a function that copies an OSThread after the ones that follow it.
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
