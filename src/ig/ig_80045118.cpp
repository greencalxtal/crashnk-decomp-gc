// ig unit .text 0x80045118-0x800451FC
// Engine unit (1 function): field registration of the meta object at
// lbl_80233368, descriptor table at lbl_801F77E0.
#include "ig/ig_object.h"

#define FLD(T, p, off) (*(T*)((igU8*)(p) + (off)))
#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);
extern void* lbl_80233368;
extern void* lbl_80232BB0;
extern char lbl_801F77E0[];
void* fn_800575B0(void* p);
void fn_8001F2FC(void* field, char value);
}

static inline void* lazyPool(void*& slot) {
    if (!slot)
        slot = fn_800575B0(lbl_802329D0->_34);
    return slot;
}

struct Tbl {
    char _pad_creators[0x10];
    char creators[4];
    char _pad_names[0x20];
    char names[4];
    char _pad_slots[0x4];
    char slots[4];
    char _pad_offsets[0x4];
    char offsets[4];
};

extern "C" void fn_80045118() {
    void* meta = lbl_80233368;
    Tbl* tbl = (Tbl*)lbl_801F77E0;
    igS32 index = fn_80056B18(meta);
    void* f;

    fn_800566BC(meta, tbl->creators, 2);
    f = fn_80056674(meta, index);
    FLD(void*, f, 0x38) = lazyPool(lbl_80232BB0);
    FLD(igU8, f, 0x3C) = 0;
    FLD(igU8, f, 0x26) = 0;
    fn_8001F2FC(fn_80056674(meta, index + 1), 1);
    fn_80056738(meta, tbl->names, tbl->slots, tbl->offsets, index);
}
