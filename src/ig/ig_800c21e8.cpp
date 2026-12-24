// ig unit .text 0x800C21E8-0x800C232C
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F1628[];
extern char lbl_8020A2A0[];
extern char lbl_8020AC7C[];
extern char lbl_8020AB20[];
void __ct__8igObjectFv(void* self);
}

struct Temp800C21E8 {
    void* vt;
    igU32 refCount;
    igObject* _08;
    igU32 _0C;
    igObject* _10;
    igU8  _14[0x2C - 0x14];
};

/* Creates a temporary instance, reads the context field at +0x390 from it and
 * destroys it again. */
extern "C" void* fn_800C21E8() {
    Temp800C21E8* o = (Temp800C21E8*)igObject::operator new(0x2C, (igMemoryPool*)0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = lbl_801F1628;
        o->_08 = 0;
        o->_10 = 0;
        o->vt = lbl_8020A2A0;
        o->vt = lbl_8020AC7C;
        o->vt = lbl_8020AB20;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vt = lbl_8020AB20;
        if (o) {
            o->vt = lbl_8020AC7C;
            if (o) {
                o->vt = lbl_8020A2A0;
                if (o) {
                    o->vt = lbl_801F1628;
                    if (&o->_10 && o->_10)
                        o->_10->release();
                    if (&o->_08 && o->_08)
                        o->_08->release();
                }
            }
        }
        igObject::operator delete(o);
    }
    return result;
}
