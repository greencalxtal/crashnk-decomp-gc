// Engine unit .text 0x8005FBB8..0x8005FCA8: default-value factory of a
// 16-byte class holding a string and an object reference (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8006BD54(void* block, void* header);
extern char lbl_801FB074[];
}

extern "C" igU32 fn_8005FBB8() {
    igObject* o = (igObject*)igObject::operator new(0x10, 0);
    if (o) {
        ::new (o) igObject;
        *(void**)o = lbl_801FB074;
        *(igS32*)((char*)o + 8) = 0;
        *(igS32*)((char*)o + 0xC) = 0;
    }
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = lbl_801FB074;
        igObject* ref = *(igObject**)((char*)o + 0xC);
        if (ref)
            ref->release();
        igStringRef* s = (igStringRef*)((char*)o + 8);
        if (s->_p) {
            igStringHeader* h = (igStringHeader*)(s->_p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        igObject::operator delete(o);
    }
    return v;
}
