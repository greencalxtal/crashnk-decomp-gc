// Engine unit .text 0x80060554..0x80060638: default-value factory of a
// 0x3C-byte class (1 function): builds an instance, reads the context's
// default-value slot, then destroys it.
#include "ig/ig_object.h"

extern "C" {
void* fn_80060A7C(void* self);
void fn_8006BD54(void* block, void* header);
extern char lbl_801FB1F0[];
extern char lbl_801FB320[];
extern char lbl_801FB55C[];
extern char lbl_801F9E10[];
}

extern "C" igU32 fn_80060554() {
    igObject* o = (igObject*)igObject::operator new(0x3C, 0);
    if (o) {
        o = (igObject*)fn_80060A7C(o);
        *(void**)o = lbl_801FB1F0;
    }
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = lbl_801FB1F0;
        *(void**)o = lbl_801FB320;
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
