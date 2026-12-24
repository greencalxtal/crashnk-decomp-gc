// Engine unit .text 0x801678B0..0x8016797C: class field registration
// (same shape as fn_8016A1A4).
#include "ig/ig_twins.h"

struct Field801678B0 {
    char _00[0x38];
    void* _38;
    igU8 _3C;
};

extern "C" {
extern igMetaObject* lbl_80242908;
extern char lbl_802247C8[];
extern void* lbl_80242910;
igS32 fn_80056B18(igMetaObject*);
void fn_800566BC(igMetaObject*, const void*, igS32);
Field801678B0* fn_80056674(igMetaObject*, igS32);
void* fn_800575B0(void*);
void fn_80056738(igMetaObject*, const void*, const void*, const void*, igS32);
}

extern "C" void fn_801678B0() {
    igMetaObject* meta = lbl_80242908;
    char* desc = lbl_802247C8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, desc + 0x24, 1);
    Field801678B0* f = fn_80056674(meta, n);
    if (lbl_80242910 == 0)
        lbl_80242910 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_80242910;
    f->_3C = 0;
    fn_80056738(meta, desc + 0x38, desc + 0x3C, desc + 0x40, n);
}
