// Engine unit .text 0x800B333C..0x800B33D4: destroys an element table (each
// element through vtable 0x2F4 in reverse, then the two arrays and the table)
// and the setter of the +0x6AC field (2 functions). Reconstructed from the
// retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU16 u16;
typedef igU32 u32;
typedef igU8 u8;

struct Entry {
    u16 count;
    u16 capacity;
    u16 size;
    u8 _06[2];
    u16* ids;
    void** data;
};

struct Vt {
    u8 _00[0x2F4];
    void (*f2F4)(void* self, s32 index);
};

extern "C" {
extern void fn_8004B2E0(void* p);
extern void fn_8004B32C(void* p);
}

extern "C" void fn_800B333C(void* self) {
    Entry* e = *(Entry**)((char*)self + 0x444);
    for (s32 i = (s32)e->count - 1; i > -1; i--)
        ((Vt*)*(void**)self)->f2F4(self, i);
    if (e) {
        fn_8004B2E0(e->data);
        fn_8004B2E0(e->ids);
        fn_8004B32C(e);
    }
    *(void**)((char*)self + 0x444) = 0;
}

extern "C" void fn_800B33CC(void* self, u32 value) {
    *(u32*)((char*)self + 0x6AC) = value;
}
