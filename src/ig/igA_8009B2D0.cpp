// Engine unit .text 0x8009B2D0..0x8009B3DC: registers the global engine object
// at lbl_80239770 with the tables at lbl_80204038, lazily resolves
// lbl_80239688, plus two field-copy helpers (3 functions). Reconstructed from
// the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_80239770;
extern char lbl_80204038[];
extern void* lbl_80239688;

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void* fn_800575B0(void* param);
void fn_8009AFF8();
}

extern "C" void fn_8009B2D0() {
    void* object = lbl_80239770;
    char* base = lbl_80204038;
    void* value = fn_80056B18(object);
    fn_800566BC(object, base + 0x1C, 2);
    void* item = fn_80056674(object, value);
    if (lbl_80239688 == 0)
        lbl_80239688 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    *(void**)((char*)item + 0x38) = lbl_80239688;
    *(igU8*)((char*)item + 0x3C) = 0;
    void* item2 = fn_80056674(object, (char*)value + 1);
    *(void**)((char*)item2 + 0x30) = (void*)fn_8009AFF8;
    fn_80056738(object, base + 0x38, base + 0x40, base + 0x48, value);
}

extern "C" void fn_8009B3B4(void* self, void* other) {
    *(void**)((char*)other + 0x5C) = *(void**)((char*)self + 0x14);
    *(void**)((char*)other + 0x58) = *(void**)((char*)self + 0x10);
}

extern "C" void fn_8009B3C8(void* self, void* other) {
    *(void**)((char*)self + 0x14) = *(void**)((char*)other + 0x5C);
    *(void**)((char*)self + 0x10) = *(void**)((char*)other + 0x58);
}
