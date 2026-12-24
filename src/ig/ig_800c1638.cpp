// ig unit .text 0x800C1638-0x800C177C
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F1628[];
extern char lbl_8020A2A0[];
extern char lbl_8020A228[];
extern char lbl_8020A0C0[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
}

struct Temp800C1638 {
    void* vt;          /* 0x00 */
    igU32 refCount;    /* 0x04 */
    igObject* _08;     /* 0x08 */
    igU32 _0C;
    igObject* _10;     /* 0x10 */
    igU8  _14[0x98 - 0x14];
};

/* Creates a temporary instance (0x98 bytes), reads the context field at +0x390
 * from it and destroys it again. The vtable chain is stored base first. */
extern "C" void* fn_800C1638() {
    Temp800C1638* o = (Temp800C1638*)__nw__8igObjectFUlP12igMemoryPool(0x98, 0);
    if (o) {
        __ct__8igObjectFv(o);
        o->vt = lbl_801F1628;
        o->_08 = 0;
        o->_10 = 0;
        o->vt = lbl_8020A2A0;
        o->vt = lbl_8020A228;
        o->vt = lbl_8020A0C0;
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vt = lbl_8020A0C0;
        if (o) {
            o->vt = lbl_8020A228;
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
        __dl__8igObjectFPv(o);
    }
    return result;
}
