// Engine unit .text 0x801657E8..0x801658B4: class field registration
// (same shape as fn_8016A1A4).
#include "ig/ig_twins.h"

struct Field801657E8 {
    char _00[0x38];
    void* _38;
    igU8 _3C;
};

extern "C" {
extern igMetaObject* lbl_802428D8;
extern char lbl_80224340[];
extern void* lbl_80242910;
igS32 fn_80056B18(igMetaObject*);
void fn_800566BC(igMetaObject*, const void*, igS32);
Field801657E8* fn_80056674(igMetaObject*, igS32);
void* fn_800575B0(void*);
void fn_80056738(igMetaObject*, const void*, const void*, const void*, igS32);
}

extern "C" void fn_801657E8() {
    igMetaObject* meta = lbl_802428D8;
    char* desc = lbl_80224340;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, desc + 0x18, 1);
    Field801657E8* f = fn_80056674(meta, n);
    if (lbl_80242910 == 0)
        lbl_80242910 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_80242910;
    f->_3C = 0;
    fn_80056738(meta, desc + 0x28, desc + 0x2C, desc + 0x30, n);
}
