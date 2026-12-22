// Engine unit .text 0x8009CEA4..0x8009CF94: registers the global engine object
// at lbl_802397E0 with the tables at lbl_80204748, plus two virtual-call
// helpers on the field at +0xC (3 functions). Reconstructed from the retail
// disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef void (*VFn1)(void*, void*);
typedef void* (*VFn0)(void*);

extern "C" {
extern void* lbl_802397E0;
extern char lbl_80204748[];

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
}

extern "C" void fn_8009CEA4() {
    void* object = lbl_802397E0;
    char* base = lbl_80204748;
    void* value = fn_80056B18(object);
    fn_800566BC(object, base + 0x18, 1);
    fn_80056738(object, base + 0x28, base + 0x2C, base + 0x30, value);
}

extern "C" void fn_8009CF1C(void* self, void* object) {
    VFn1 slot = ((VFn1*)(*(void***)object))[0x22C / 4];
    slot(object, *(void**)((char*)self + 0x0C));
}

extern "C" void fn_8009CF54(void* self, void* object) {
    VFn0 slot = ((VFn0*)(*(void***)object))[0x230 / 4];
    *(void**)((char*)self + 0x0C) = slot(object);
}
