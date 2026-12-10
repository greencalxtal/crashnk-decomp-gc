// Engine unit .text 0x8004FE60..0x8004FF48: tears down the memory pool list of
// the global engine context (fn_8004FE60).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_8004E0AC(void* pool);
extern "C" void fn_8004F6A8(void* pool);

extern "C" void fn_8004FE60(void) {
    void* pool;
    if (lbl_802329D0->_5C != 0) {
        pool = lbl_802329D0->_34;
        lbl_802329D0->_34 = lbl_802329D0->_30;
        lbl_802329D0->_30 = pool;
        lbl_802329D0->_5C = 0;
    }
    if (lbl_802329D0->_34 != 0 && lbl_802329D0->_34 != lbl_802329D0->_30) {
        ((igObjectVt0*)lbl_802329D0->_34)->v0x140();
        fn_8004E0AC(lbl_802329D0->_34);
        lbl_802329D0->_34 = 0;
    }
    fn_8004F6A8(lbl_802329D0->_30);
    fn_8004E0AC(lbl_802329D0->_30);
    lbl_802329D0->_30 = 0;
}
