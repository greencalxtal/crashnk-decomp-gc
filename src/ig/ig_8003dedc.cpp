// Thread manager: join. .text 0x8003DEDC-0x8003DF50.
#include "ig/ig_gamecube_thread.h"

extern "C" igResult fn_8003DEDC(void* manager, igGamecubeThread* thread) {
    thread->_semaphore->lock(1);
    thread->_semaphore->signal();
    return lbl_802339D8;
}
