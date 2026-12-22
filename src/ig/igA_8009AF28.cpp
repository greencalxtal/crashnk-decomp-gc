// Engine unit .text 0x8009AF28..0x8009AFF8: registers the global engine object
// at lbl_80239760 with the tables at lbl_80203F00 and forwards the index at
// +0x24 of the object at +0xC (1 registration function and 1 forwarder).
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

extern "C" {
extern void* lbl_80239760;
extern char lbl_80203F00[];

void* fn_80056B18(void* object);
void fn_800566BC(void* object, void* table, igS32 count);
void* fn_80056674(void* object, void* value);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
void fn_800E883C(void* object, igS32 index);
void fn_8009AB94();
}

extern "C" void fn_8009AF28() {
    void* object = lbl_80239760;
    char* base = lbl_80203F00;
    void* value = fn_80056B18(object);
    fn_800566BC(object, base + 0x14, 2);
    void* item = fn_80056674(object, (char*)value + 1);
    *(void**)((char*)item + 0x30) = (void*)fn_8009AB94;
    fn_80056738(object, base + 0x30, base + 0x38, base + 0x40, value);
}

extern "C" void fn_8009AFB8(void* self, void* object) {
    void* target = *(void**)((char*)self + 0x0C);
    if (target == 0)
        return;
    igS32 index = *(igS32*)((char*)target + 0x24);
    if (index == -1)
        return;
    fn_800E883C(object, index);
}
