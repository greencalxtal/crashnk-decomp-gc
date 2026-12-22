// Engine unit .text 0x8009E120..0x8009E204: registers the global engine object
// at lbl_80239820 with the tables at lbl_80204BD8, lazily resolves
// lbl_80239888 and installs the next initializer at +0x3C (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239820;
extern char lbl_80204BD8[];
extern void* lbl_80239888;

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void* fn_800575B0(void* param);
void fn_8009E204();
}

extern "C" void fn_8009E120() {
    void* object = lbl_80239820;
    char* base = lbl_80204BD8;
    void* value = fn_80056B18(object);
    fn_800566BC(object, base + 0x1C, 1);
    void* item = fn_80056674(object, value);
    if (lbl_80239888 == 0)
        lbl_80239888 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)((char*)item + 0x38) = lbl_80239888;
    *(igU8*)((char*)item + 0x34) = 1;
    fn_80056738(object, base + 0x30, base + 0x34, base + 0x38, value);
    *(void**)((char*)lbl_80239820 + 0x3C) = (void*)fn_8009E204;
}
