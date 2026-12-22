// Engine unit .text 0x800AD118..0x800AD1D0: registers the global engine object
// at lbl_80239AB0 with the tables at lbl_80207B10, sets a default vector and a
// float on two registered items (1 function). Reconstructed from the retail
// disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239AB0;
extern char lbl_80207B10[];
extern igF32 lbl_801E7150;
extern igF32 lbl_801E7154;

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void fn_800ADC60(void* object, igF32* vector);
void fn_8003A1D4(void* object, igF32 value);
}

extern "C" void fn_800AD118() {
    void* object = lbl_80239AB0;
    char* table = lbl_80207B10;
    void* value = fn_80056B18(object);
    fn_800566BC(object, table + 0xC, 2);
    void* item = fn_80056674(object, value);
    igF32 vector[3] = {lbl_801E7150, lbl_801E7150, lbl_801E7150};
    fn_800ADC60(item, vector);
    fn_8003A1D4(fn_80056674(object, (char*)value + 1), lbl_801E7154);
    fn_80056738(object, table + 0x24, table + 0x2C, table + 0x34, value);
}
