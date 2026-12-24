// ig unit .text 0x80046CD0-0x80046D48
// Engine unit (1 function): field registration of the meta object at
// lbl_802333B8, descriptor table at lbl_801F7C18.
#include "ig/ig_types.h"

extern "C" {
igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, void* creators, igS32 count);
void* fn_80056674(void* meta, igS32 index);
void fn_80056738(void* meta, void* a, void* b, void* c, igS32 index);
extern void* lbl_802333B8;
extern char lbl_801F7C18[];
}

struct Tbl {
    char _pad_creators[0xC];
    char creators[4];
    char _pad_names[0x14];
    char names[4];
    char slots[4];
    char offsets[4];
};

extern "C" void fn_80046CD0() {
    void* meta = lbl_802333B8;
    Tbl* tbl = (Tbl*)lbl_801F7C18;
    igS32 index = fn_80056B18(meta);

    fn_800566BC(meta, tbl->creators, 1);
    fn_80056738(meta, tbl->names, tbl->slots, tbl->offsets, index);
}
