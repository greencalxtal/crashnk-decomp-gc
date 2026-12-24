// ig unit .text 0x800C24D4-0x800C25C8
#include "ig/ig_object.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* names, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 first);
}
extern "C" {
extern void* lbl_8023A6D8;
extern void* lbl_8023A728;
extern char lbl_8020ABA0[];
void* fn_800575B0(void* context);
void fn_80045A94(void* field, igS32 value);
}

struct Field800C24D4 {
    igU8  _00[0x38];
    void* _38;
    igU8  _3C;
};

extern "C" void fn_800C24D4() {
    void* meta = lbl_8023A6D8;
    char* const base = lbl_8020ABA0;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x20, 6);
    Field800C24D4* f = (Field800C24D4*)fn_80056674(meta, n);
    if (!lbl_8023A728)
        lbl_8023A728 = fn_800575B0(lbl_802329D0->_34);
    f->_38 = lbl_8023A728;
    f->_3C = 0;
    fn_80045A94(fn_80056674(meta, n + 4), 0x280);
    fn_80045A94(fn_80056674(meta, n + 5), 0x1E0);
    fn_80056738(meta, base + 0x94, base + 0xAC, base + 0xC4, n);
}
