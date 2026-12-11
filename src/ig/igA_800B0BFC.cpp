// Engine unit .text 0x800B0BFC..0x800B0D1C: three copies of the same hash
// table insert, each against its own global table (3 functions).
// Reconstructed from the retail disassembly. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU8 u8;

struct Hash {
    u8 _00[8];
    s32 count;
    u8 _0C[4];
    void** table;
};

extern "C" {
extern void* lbl_80239D14;
extern void* lbl_80239D18;
extern void* lbl_80239D1C;
}

static void insert(void* global, Hash* h, Hash* key, void* value) {
    s32 a = key->count;
    s32 b = h->count;
    s32 index;
    if (b < a)
        index = a * (a + 2) - b;
    else
        index = a + b * b;
    Hash* g = (Hash*)global;
    if (g->count == 0)
        return;
    if (index < 0)
        return;
    if (index >= g->count)
        return;
    g->table[index] = value;
}

extern "C" void fn_800B0BFC(Hash* h, Hash* key, void* value) {
    insert(lbl_80239D14, h, key, value);
}

extern "C" void fn_800B0C5C(Hash* h, Hash* key, void* value) {
    insert(lbl_80239D18, h, key, value);
}

extern "C" void fn_800B0CBC(Hash* h, Hash* key, void* value) {
    insert(lbl_80239D1C, h, key, value);
}
