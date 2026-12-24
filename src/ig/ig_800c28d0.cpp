// ig unit .text 0x800C28D0-0x800C29B8
#include "ig/ig_object.h"

extern "C" {
extern char lbl_8020AED0[];
extern char lbl_802111E0[];
extern char lbl_80212F8C[];
void __ct__8igObjectFv(void* self);
}

struct Temp800C28D0 {
    void* vt;
    igU32 refCount;
    igU8  _08[0x18 - 0x08];
    igObject* _18;
    igU32 _1C;
    igU8  _20[0x48 - 0x20];
};

/* Creates a temporary instance, reads the context field at +0x390 from it and
 * destroys it again. */
extern "C" void* fn_800C28D0() {
    Temp800C28D0* o = (Temp800C28D0*)igObject::operator new(0x48, (igMemoryPool*)0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = lbl_8020AED0;
        o->vt = lbl_802111E0;
        o->_18 = 0;
        o->_1C = 0;
        o->vt = lbl_80212F8C;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vt = lbl_80212F8C;
        if (o) {
            o->vt = lbl_802111E0;
            if (&o->_18 && o->_18)
                o->_18->release();
        }
        igObject::operator delete(o);
    }
    return result;
}
