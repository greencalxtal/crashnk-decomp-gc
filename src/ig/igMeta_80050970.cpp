// Engine unit .text 0x80050970..0x80050A64: clears the object collection of
// the engine context, releasing every entry that is not the current pool
// (fn_80050970).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_8004E158(void* object);

extern "C" void fn_80050970(void* self) {
    void* head = lbl_802329D0->_30;
    void* current = lbl_802329D0->_34;
    ((igObjectVt*)self)->v0x040(lbl_802329D0);
    if (lbl_802329D0->_73)
        ((igObjectVt2*)self)->v0x068(self, (void*)0);
    fn_8004E158(0);
    for (igS32 i = 0x26; i >= 0; i--) {
        void* p = ((igObjectVt2*)self)->v0x008(self, (void*)i);
        if (p) {
            if (p != head && p != current)
                ((igObjectVt0*)p)->v0x074();
            ((igObjectVt3*)self)->v0x010(self, (void*)i, (void*)0);
        }
    }
}
