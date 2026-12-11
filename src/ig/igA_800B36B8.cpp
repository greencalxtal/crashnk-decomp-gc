// Engine unit .text 0x800B36B8..0x800B3740: selects an element by id when it
// is in range and not already registered, and the accessor that clears the
// selection and reports whether it was empty (2 functions). Reconstructed
// from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU16 u16;
typedef igU8 u8;

struct Entry {
    u16 count;
    u16 capacity;
    u16 size;
    u8 _06[2];
    u16* ids;
    void** data;
};

extern "C" void fn_800B36B8(void* self, s32 id) {
    Entry* e = *(Entry**)((char*)self + 0x444);
    int ok;
    if (id < e->count && id >= 0) {
        ok = 1;
        for (u16 i = 0; i < e->size; i++) {
            if (e->ids[i] == id) {
                ok = 0;
                break;
            }
        }
    } else {
        ok = 0;
    }
    if (!ok)
        return;
    *(s32*)((char*)self + 0x448) = id;
    *(u8*)((char*)self + 0x44C) = 0;
}

extern "C" s32 fn_800B3728(void* self) {
    *(s32*)((char*)self + 0x448) = -1;
    return *(u8*)((char*)self + 0x44C) == 0;
}
