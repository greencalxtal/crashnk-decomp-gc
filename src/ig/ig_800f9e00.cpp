// ig unit .text 0x800F9E00-0x800F9F28
// fn_800F9E00: sets up four fields of the meta object lbl_8023EC88 (three vectors
// and the 0x38 word of the fourth), then registers the field list. No arguments.

#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_8023EC88;
extern char lbl_80215F10[];
extern igU32 lbl_80239590;
extern const igF32 lbl_801E7A18;
extern const igF32 lbl_801E7A1C;
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
void* fn_80056674(void* meta, igS32 index);
igS32 fn_80056B18(void* meta);
igU32 fn_800575B0(void* p);
void fn_800ADC60(void* field, const igF32* v);
}

struct NameTable {
    char _0[0x14];
    char _14[0x30];
    char _44[0x10];
    char _54[0x10];
    char _64[0x4];
};

extern "C" void fn_800F9E00(void) {
    void* meta = lbl_8023EC88;
    NameTable* t = (NameTable*)lbl_80215F10;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, t->_14, 4);
    void* first = fn_80056674(meta, n + 1);
    igF32 v1[3];
    v1[2] = lbl_801E7A1C;
    v1[0] = lbl_801E7A18;
    v1[1] = lbl_801E7A18;
    fn_800ADC60(first, v1);
    void* second = fn_80056674(meta, n + 2);
    igF32 v2[3];
    v2[0] = lbl_801E7A18;
    v2[1] = lbl_801E7A18;
    v2[2] = lbl_801E7A18;
    fn_800ADC60(second, v2);
    void* field = fn_80056674(meta, n + 3);
    if (lbl_80239590 == 0)
        lbl_80239590 = fn_800575B0(*(void**)((igU8*)lbl_802329D0 + 0x34));
    *(igU32*)((igU8*)field + 0x38) = lbl_80239590;
    *((igU8*)field + 0x26) = 0;
    fn_80056738(meta, t->_44, t->_54, t->_64, n);
}
