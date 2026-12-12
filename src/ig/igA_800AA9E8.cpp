// Engine unit .text 0x800AA9E8..0x800AAA78: registers the global engine object
// at lbl_80239A88 with the tables at lbl_802078B8 and installs fn_800A669C at
// +0x34 (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239A88;
extern char lbl_802078B8[];

void* fn_80056B18(void* meta);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void fn_800A669C();
}

#pragma optimization_level 1
extern "C" void fn_800AA9E8() {
    char* table = lbl_802078B8;
    void* object = lbl_80239A88;
    void* value = fn_80056B18(object);
    fn_800566BC(object, table + 8, 3);
    void* item = fn_80056674(object, (char*)value + 2);
    *(void**)((char*)item + 0x34) = (void*)fn_800A669C;
    fn_80056738(object, table + 0x2C, table + 0x38, table + 0x44, value);
}
#pragma optimization_level 4
