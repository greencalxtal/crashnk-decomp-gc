// Engine unit .text 0x8009AB04..0x8009AB94: registers the global engine object
// at lbl_80239750 with the tables at lbl_80203DC0 and installs the handler at
// +0x30 (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239750;
extern char lbl_80203DC0[];

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void fn_8009A770();
}

extern "C" void fn_8009AB04() {
    void* object = lbl_80239750;
    char* table = lbl_80203DC0;
    void* value = fn_80056B18(object);
    fn_800566BC(object, table + 0x1C, 2);
    void* item = fn_80056674(object, (char*)value + 1);
    *(void**)((char*)item + 0x30) = (void*)fn_8009A770;
    fn_80056738(object, table + 0x38, table + 0x40, table + 0x48, value);
}
