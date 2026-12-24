// ig unit .text 0x800C1B14-0x800C1D68
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F1628[];
extern char lbl_8020A2A0[];
extern char lbl_80210970[];
extern char lbl_802128EC[];
void* __nw__8igObjectFUlP12igMemoryPool(igU32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800A66FC(void* p);
}

struct Obj800C1B14 {
    void* vt;            /* 0x00 */
    igU32 refCount;      /* 0x04 */
    igObject* _08;       /* 0x08 */
    igU32 _0C;
    igObject* _10;       /* 0x10 */
    igU8  _14[0x18 - 0x14];
    igObject* _18;       /* 0x18 */
    igU8  _1C[0x28 - 0x1C];
    igU8  _28[0x40];     /* embedded sub-objects, one fn_800A66FC call each */
    igU8  _68[0x40];
    igU8  _A8[0x40];
    igU8  _E8[0x40];
    igU8  _128[0x40];
    igU8  _168[0x18C - 0x168];
    igObject* _18C;      /* 0x18C */
    igObject* _190;      /* 0x190 */
    igObject* _194;      /* 0x194 */
    igU8  _198[0x1B0 - 0x198];
    igU8  _1B0[0x1FC - 0x1B0];
};

extern "C" void* fn_800C1B14() {
    Obj800C1B14* o = (Obj800C1B14*)__nw__8igObjectFUlP12igMemoryPool(0x1FC, 0);
    if (o) {
        Obj800C1B14* p = o;
        __ct__8igObjectFv(o);
        o->vt = lbl_801F1628;
        o->_08 = 0;
        o->_10 = 0;
        o->vt = lbl_8020A2A0;
        p->vt = lbl_80210970;
        p->_18 = 0;
        fn_800A66FC(p->_28);
        fn_800A66FC(p->_68);
        fn_800A66FC(p->_A8);
        fn_800A66FC(p->_E8);
        fn_800A66FC(p->_128);
        o->vt = lbl_802128EC;
        o->_18C = 0;
        o->_190 = 0;
        o->_194 = 0;
        fn_800A66FC(o->_1B0);
    }
    void* result = *(void**)((char*)o + lbl_802329D0->_390);
    if (o) {
        o->vt = lbl_802128EC;
        if (&o->_194 && o->_194)
            o->_194->release();
        if (&o->_190 && o->_190)
            o->_190->release();
        if (&o->_18C && o->_18C)
            o->_18C->release();
        if (o) {
            o->vt = lbl_80210970;
            if (&o->_18 && o->_18)
                o->_18->release();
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
