// Engine unit .text 0x8009EB9C..0x8009EC14: feeds the global engine object at
// lbl_80239840 and the constant table at lbl_80205178 into the two
// registration calls (1 function). Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern void* lbl_80239840;
extern char lbl_80205178[];

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

extern "C" void fn_8009EB9C() {
    void* object = lbl_80239840;
    void* value = fn_80056B18(object);
    fn_800566BC(object, lbl_80205178 + 0x1C, 16);
    fn_80056738(object, lbl_80205178 + 0x214, lbl_80205178 + 0x254,
                lbl_80205178 + 0x294, value);
}
