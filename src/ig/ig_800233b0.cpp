// Engine unit .text 0x800233B0..0x800234A0: default-value factory of a
// 0x14-byte class holding a string and an object reference (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8006BD54(void* block, void* chunk);
extern char lbl_801F1704[];
}

extern "C" igU32 fn_800233B0() {
    igObject* o = (igObject*)igObject::operator new(0x14, 0);
    if (o) {
        ::new (o) igObject;
        *(void**)o = lbl_801F1704;
        *(igS32*)((char*)o + 8) = 0;
        *(igS32*)((char*)o + 0xC) = 0;
    }
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = lbl_801F1704;
        igStringRef* s = (igStringRef*)((char*)o + 0xC);
        if (s) {
            if (s->_p) {
                igStringHeader* h = (igStringHeader*)(s->_p - 8);
                if (--h->count == 0)
                    fn_8006BD54(h->block, h);
            }
        }
        igObject** rf = (igObject**)((char*)o + 8);
        if (rf) {
            igObject* ref = *rf;
            if (ref)
                ref->release();
        }
        igObject::operator delete(o);
    }
    return v;
}
