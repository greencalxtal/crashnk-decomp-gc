// Engine unit .text 0x8009D5EC..0x8009D708: registers the global engine object
// at lbl_802397F0 with the tables at lbl_80204990, configures three
// sub-objects and lazily resolves lbl_8023ACD8 (1 function). Reconstructed
// from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_802397F0;
extern char lbl_80204990[];
extern void* lbl_8023ACD8;
extern igF32 lbl_801E6F90;

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80045A94(void* value, igS32 flag);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void* fn_800575B0(void* param);
void fn_8003A1D4(void* value, igF32 f);
}

extern "C" void fn_8009D5EC() {
    void* object = lbl_802397F0;
    char* base = lbl_80204990;
    void* value = fn_80056B18(object);
    fn_800566BC(object, base + 0x18, 7);
    fn_80045A94(fn_80056674(object, (char*)value + 2), 639);
    fn_80045A94(fn_80056674(object, (char*)value + 3), 447);
    void* item = fn_80056674(object, (char*)value + 4);
    if (lbl_8023ACD8 == 0)
        lbl_8023ACD8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)((char*)item + 0x38) = lbl_8023ACD8;
    *(igU8*)((char*)item + 0x26) = 0;
    *(igU8*)((char*)item + 0x28) = 1;
    *(igU8*)((char*)item + 0x27) = 1;
    *(igU8*)((char*)item + 0x2C) = 3;
    fn_8003A1D4(fn_80056674(object, (char*)value + 6), lbl_801E6F90);
    fn_80056738(object, base + 0x60, base + 0x7C, base + 0x98, value);
}
