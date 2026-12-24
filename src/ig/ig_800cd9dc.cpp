// ig unit .text 0x800CD9DC-0x800CDB08
// Engine unit (1 function): registers five fields on the meta object at
// lbl_8023AB90 from the name table at lbl_80210128 and sets their defaults.
#include "ig/ig_types.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80071258();
void fn_80031D30(void* field, const char* name);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);
void fn_800BFFC0();
void fn_800C848C();
extern void* lbl_8023AB90;
extern igU32 lbl_80233D1C;
extern igU32 lbl_80233500;
extern igU8 lbl_80210128[];
}

extern "C" void fn_800CD9DC() {
    void* meta = lbl_8023AB90;
    igU8* tbl = lbl_80210128;
    igS32 n = fn_80056B18(meta);
    fn_800566BC(meta, tbl + 0x10, 5);
    void* e = fn_80056674(meta, n);
    if (lbl_80233D1C == 0)
        fn_80071258();
    FLD(igU32, e, 0x3C) = lbl_80233D1C;
    FLD(igU8, e, 0x35) = 1;
    FLD(igU8, e, 0x40) = 1;
    FLD(igU8, e, 0x41) = 1;
    void* e2 = fn_80056674(meta, n + 2);
    fn_80031D30(e2, (const char*)(tbl + 0x9C));
    FLD(void*, e2, 0x34) = (void*)fn_800C848C;
    void* e3 = fn_80056674(meta, n + 4);
    FLD(igU32, e3, 0x38) = lbl_80233500;
    FLD(igU8, e3, 0x24) = 3;
    FLD(igU8, e3, 0x26) = 0;
    FLD(igU8, e3, 0x28) = 1;
    FLD(igU8, e3, 0x27) = 1;
    fn_80056738(meta, tbl + 0x60, tbl + 0x74, tbl + 0x88, n);
    FLD(void*, lbl_8023AB90, 0x3C) = (void*)fn_800BFFC0;
}
