// Engine unit .text 0x800636A8..0x800636F4: field-name lookup by index
// (1 function): the first ten are static names, then the per-class list.
#include "ig/ig_object.h"

extern "C" {
extern void* lbl_801E6638[];
extern char lbl_8020C66C[]; // the default name pointer is +8 inside this object
}

extern "C" void* fn_800636A8(void* self, igS32 index) {
    if (index < 10)
        return lbl_801E6638[index];
    void* list = *(void**)((char*)self + 0x10);
    igS32 offset = index * 4 - 40;
    void* elem = *(void**)((char*)(*(void**)((char*)list + 0x10)) + offset);
    void* name = *(void**)((char*)elem + 8);
    if (name)
        return name;
    return *(void**)(lbl_8020C66C + 8);
}
