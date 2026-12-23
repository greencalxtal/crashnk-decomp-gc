// Engine unit .text 0x8005EC8C..0x8005ED9C: default-value factory of a
// 0x14-byte class holding two strings (1 function).
#include "ig/ig_object.h"

extern "C" {
void fn_8006BD54(void* block, void* header);
extern char __vt__13igNamedObject[];
extern char lbl_801FAD80[]; // igPluginRepository vtable
}

extern "C" igU32 fn_8005EC8C() {
    igObject* o = (igObject*)igObject::operator new(0x14, 0);
    if (o) {
        ::new (o) igObject;
        *(void**)o = __vt__13igNamedObject;
        *(igS32*)((char*)o + 8) = 0;
        *(void**)o = lbl_801FAD80;
        *(igS32*)((char*)o + 0xC) = 0;
    }
    igU32 v = *(igU32*)((char*)o + lbl_802329D0->_390);
    if (o) {
        *(void**)o = lbl_801FAD80;
        igStringRef* a = (igStringRef*)((char*)o + 0xC);
        if (a->_p) {
            igStringHeader* h = (igStringHeader*)(a->_p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        igStringRef* b = (igStringRef*)((char*)o + 8);
        if (b->_p) {
            igStringHeader* h = (igStringHeader*)(b->_p - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        igObject::operator delete(o);
    }
    return v;
}
