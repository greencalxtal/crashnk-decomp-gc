// ig unit .text 0x800CDC90-0x800CDD20
// Engine unit (1 function): registers one field on the meta object at
// lbl_8023ABA8 using the name table at lbl_802101C8 and a float default.
#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_8003A1D4(void* field, igF32 value);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);
extern void* lbl_8023ABA8;
extern igU8 lbl_802101C8[];
extern igF32 lbl_801E7348;
}

extern "C" void fn_800CDC90() {
    void* meta = lbl_8023ABA8;
    igU8* tbl = lbl_802101C8;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, tbl + 0x10, 1);
    fn_8003A1D4(fn_80056674(meta, n), lbl_801E7348);
    fn_80056738(meta, tbl + 0x1C, tbl + 0x20, tbl + 0x24, n);
}
