// Engine unit .text 0x800A9378..0x800A9404: registers the global engine object
// at lbl_80239A70 with the tables at lbl_80207718 (1 function), the same shape
// as the fn_800AECB0 unit. Reconstructed from the retail disassembly.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern void* lbl_80239A70;
extern char lbl_80207718[];

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80045A94(void* value, igS32 flag);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

extern "C" void fn_800A9378() {
    void* object = lbl_80239A70;
    void* value = fn_80056B18(object);
    fn_800566BC(object, lbl_80207718 + 0x24, 1);
    fn_80045A94(fn_80056674(object, value), 1);
    fn_80056738(object, lbl_80207718 + 0x30, lbl_80207718 + 0x34,
                lbl_80207718 + 0x38, value);
}
