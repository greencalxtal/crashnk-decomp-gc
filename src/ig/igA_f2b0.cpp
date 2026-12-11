// Engine unit .text 0x8005F2B0..0x8005F408: default-value factory of a
// 0x18-byte class with three object references and one string
// (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8006BD54(void* block, void* header);
extern char lbl_801FACDC[];
}

extern "C" igU32 fn_8005F2B0() {
    igObject* o = (igObject*)igObject::operator new(0x18, 0);
    if (o) {
        ::new (o) igObject;
        *(void**)o = lbl_801FACDC;
        *(igS32*)((char*)o + 8) = 0;
        *(igS32*)((char*)o + 0xC) = 0;
        *(igS32*)((char*)o + 0x10) = 0;
        *(igS32*)((char*)o + 0x14) = 0;
    }
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = lbl_801FACDC;
        igObject** r14 = (igObject**)((char*)o + 0x14);
        if (*r14)
            (*r14)->release();
        igObject** r10 = (igObject**)((char*)o + 0x10);
        if (*r10)
            (*r10)->release();
        igObject** rc = (igObject**)((char*)o + 0xC);
        if (*rc)
            (*rc)->release();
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
