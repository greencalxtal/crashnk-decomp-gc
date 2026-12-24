// ig unit .text 0x800466D0-0x8004679C
// Engine unit (1 function): field registration of the meta object at
// lbl_80233398, descriptor table at lbl_801F7BC0.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);
extern void* lbl_80233398;
extern void* lbl_80233854;
extern char lbl_801F7BC0[];
void fn_8005DE90();
}

struct Tbl {
    char _pad_creators[0x18];
    char creators[4];
    char _pad_names[0x14];
    char names[4];
    char _pad_slots[0x4];
    char slots[4];
    char _pad_offsets[0x4];
    char offsets[4];
};

extern "C" void fn_800466D0() {
    void* meta = lbl_80233398;
    Tbl* tbl = (Tbl*)lbl_801F7BC0;
    igS32 index = fn_80056B18(meta);
    void* f;

    fn_800566BC(meta, tbl->creators, 2);
    f = fn_80056674(meta, index);
    if (!lbl_80233854)
        fn_8005DE90();
    FLD(void*, f, 0x3C) = lbl_80233854;
    FLD(igS32, f, 0x38) = 0x20;
    FLD(igU8, f, 0x34) = 1;
    FLD(igU8, f, 0x35) = 1;
    FLD(igU8, f, 0x40) = 1;
    FLD(igU8, f, 0x41) = 1;
    FLD(igU8, f, 0x42) = 0;
    fn_80056738(meta, tbl->names, tbl->slots, tbl->offsets, index);
}
