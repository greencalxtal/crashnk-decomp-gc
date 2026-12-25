// Engine unit .text 0x8009E3D8..0x8009E4AC: registers the global engine object
// at lbl_80239828 with the tables at lbl_80204C18, lazily creates
// lbl_80233394 and installs the next initializer at +0x3C (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239828;
extern char lbl_80204C18[];
extern void* lbl_80233394;

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void* fn_80045CE0();
void fn_8009E4AC();
}

extern "C" void fn_8009E3D8() {
    void* object = lbl_80239828;
    char* base = lbl_80204C18;
    void* value = fn_80056B18(object);
    fn_800566BC(object, base + 0x10, 2);
    void* item = fn_80056674(object, value);
    if (lbl_80233394 == 0)
        fn_80045CE0();  // sets lbl_80233394 itself
    *(void**)((char*)item + 0x3C) = lbl_80233394;
    *(igU8*)((char*)item + 0x35) = 1;
    *(igU8*)((char*)item + 0x40) = 1;
    *(igU8*)((char*)item + 0x41) = 1;
    fn_80056738(object, base + 0x30, base + 0x38, base + 0x40, value);
    *(void**)((char*)lbl_80239828 + 0x3C) = (void*)fn_8009E4AC;
}
