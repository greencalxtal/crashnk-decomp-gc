// Engine unit .text 0x8009DCF8..0x8009DDCC: registers the global engine object
// at lbl_80239818 with the tables at lbl_80204B28 and lazily resolves
// lbl_8023B010 (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239818;
extern char lbl_80204B28[];
extern void* lbl_8023B010;

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void* fn_800575B0(void* param);
}

extern "C" void fn_8009DCF8() {
    void* object = lbl_80239818;
    char* base = lbl_80204B28;
    void* value = fn_80056B18(object);
    fn_800566BC(object, base + 0x2C, 1);
    void* item = fn_80056674(object, value);
    if (lbl_8023B010 == 0)
        lbl_8023B010 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)((char*)item + 0x38) = lbl_8023B010;
    *(igU8*)((char*)item + 0x26) = 0;
    *(igU8*)((char*)item + 0x28) = 1;
    *(igU8*)((char*)item + 0x27) = 1;
    fn_80056738(object, base + 0x40, base + 0x44, base + 0x48, value);
}
