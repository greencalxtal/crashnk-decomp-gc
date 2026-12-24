// ig unit .text 0x8004584C-0x800458D8
// Engine unit (1 function): field registration of the meta object at
// lbl_80233380, descriptor table at lbl_801F7A30.
#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);
extern void* lbl_80233380;
extern char lbl_801F7A30[];
void fn_80045A94(void* field, igS32 value);
}

struct Tbl {
    char _pad_creators[0x1C];
    char creators[4];
    char _pad_names[0x8];
    char names[4];
    char slots[4];
    char offsets[4];
};

extern "C" void fn_8004584C() {
    void* meta = lbl_80233380;
    Tbl* tbl = (Tbl*)lbl_801F7A30;
    igS32 index = fn_80056B18(meta);

    fn_800566BC(meta, tbl->creators, 1);
    fn_80045A94(fn_80056674(meta, index), 1);
    fn_80056738(meta, tbl->names, tbl->slots, tbl->offsets, index);
}
