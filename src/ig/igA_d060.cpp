// Engine unit .text 0x8005D060..0x8005D144: default-value factory of a
// 0x44-byte class (1 function): builds an instance, reads the context's
// default-value slot, then destroys it.
#include "ig/ig_object.h"

extern "C" {
void fn_8005DCD0(void* self);
void fn_8006BD54(void* block, void* header);
extern char lbl_801FAA20[];
extern char lbl_801FAB58[];
extern char lbl_801FB55C[];
extern char lbl_801F9E10[];
}

extern "C" igU32 fn_8005D060() {
    void* o = igObject::operator new(0x44, 0);
    if (o) {
        fn_8005DCD0(o);
        *(void**)o = lbl_801FAA20;
    }
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = lbl_801FAA20;
        *(void**)o = lbl_801FAB58;
        *(void**)o = lbl_801FB55C;
        *(void**)o = lbl_801F9E10;
        igStringRef* s = (igStringRef*)((char*)o + 0xC);
        if (s->_p) {
            igStringHeader* h = (igStringHeader*)(s->_p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        igObject::operator delete(o);
    }
    return v;
}
