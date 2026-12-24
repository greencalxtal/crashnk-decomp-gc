// ig unit .text 0x800FBA88-0x800FBB3C
// fn_800FBA88: adds a field to the meta object lbl_8023F200 (name table lbl_802163C0),
// sets its getter to fn_800FB72C and gives the next field the value lbl_801E7A20.

#include "ig/ig_twins.h"

extern "C" {
extern igMetaObject* lbl_8023F200;
extern char lbl_802163C0[];
extern const igF32 lbl_801E7A20;
void* fn_800FB72C(void);
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, igS32 index);
void fn_80031D30(void* field, const char* name);
void fn_8003A1D4(void* field, igF32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);
}

struct NameTable {
    char _0[0xC];
    char _c[0x7C];
    char _88[0x1C];
    char _a4[0x1C];
    char _c0[0x1C];
    char _dc[0x4];
};

extern "C" void fn_800FBA88(void) {
    NameTable* t = (NameTable*)lbl_802163C0;
    igMetaObject* meta = lbl_8023F200;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, t->_c, 7);
    igU8* field = (igU8*)fn_80056674(meta, n);
    fn_80031D30(field, t->_dc);
    *(void**)(field + 0x34) = (void*)fn_800FB72C;
    fn_8003A1D4(fn_80056674(meta, n + 1), lbl_801E7A20);
    fn_80056738(meta, t->_88, t->_a4, t->_c0, n);
}
