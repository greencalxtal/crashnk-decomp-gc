// Engine unit .text 0x8005DDC4..0x8005DE90: default-value factory of a
// 0x40-byte class (1 function): builds an instance, reads the context's
// default-value slot, then destroys it.
#include "ig/ig_object.h"

extern "C" {
void* fn_8005DCD0(void* self);
extern char lbl_801FAB58[];
extern char lbl_801FB55C[];
extern char lbl_801F9E10[];
}

struct StringObj {
    void* vtable;       // 0x00
    igU32 refCount;     // 0x04
    igU32 _08;
    igStringRef string; // 0x0C
};

extern "C" igU32 fn_8005DDC4() {
    StringObj* o = (StringObj*)igObject::operator new(0x40, 0);
    if (o)
        o = (StringObj*)fn_8005DCD0(o);
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        // inlined destructor chain: every base level tests `this` again
        o->vtable = lbl_801FAB58;
        if (o) {
            o->vtable = lbl_801FB55C;
            if (o) {
                o->vtable = lbl_801F9E10;
                o->string.~igStringRef();
            }
        }
        igObject::operator delete(o);
    }
    return v;
}
