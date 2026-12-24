// ig unit .text 0x800E5598-0x800E5744
// GX resource-id pools (texcoord gens, matrices, textures, lights) and their
// static initializer.

#include "ig/ig_types.h"

typedef igU8 u8;
typedef igS8 s8;
typedef igU32 u32;
typedef igS32 s32;

struct TexIdPool {
    u8* ids;           // +0x00
    const u8* values;  // +0x04
    const char* name;  // +0x08
    u8 counter;        // +0x0C
    u8 max;            // +0x0D
};

extern "C" {
void __register_global_object(void*, void*, void*);
void fn_800E5744(void* self, int v);
void fn_800E5608();
extern s8 lbl_8023B785;    // init guard
extern u8 lbl_8023B784;    // overflow flag
extern u8 lbl_8023B4E0[];  // ids arrays, destructor records and pools
extern u8 lbl_801E7510[];
extern u8 lbl_801E7518[];
extern u8 lbl_801E7520[];
extern u8 lbl_801E752C[];
extern char lbl_80212A00[];
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_800E5608;
#pragma force_active off

extern "C" s32 fn_800E5598(TexIdPool* pool, s32 idx) {
    u8 n = pool->counter;
    if (n < pool->max) {
        pool->counter = n + 1;
        pool->ids[idx] = n;
        return n;
    }
    // Retail keeps a lazily initialised "pool overflowed" flag.
    if (!lbl_8023B785) {
        lbl_8023B785 = 1;
        lbl_8023B784 = 0;
    }
    if (lbl_8023B784 == 0) {
        lbl_8023B784 = 1;
    }
    return 0;
}

static inline void initPool(u8* base, u32 pool, u32 ids, u32 rec, const u8* values,
                            const char* name, u8 max) {
    TexIdPool* p = (TexIdPool*)(base + pool);
    p->ids = base + ids;
    p->values = values;
    p->name = name;
    p->max = max;
    p->counter = 0;
    __register_global_object(p, (void*)fn_800E5744, base + rec);
}

extern "C" void fn_800E5608() {
    u8* base = lbl_8023B4E0;
    char* names = lbl_80212A00;
    initPool(base, 0x210, 0x1F0, 0x204, lbl_801E7518, names, 8);
    initPool(base, 0x240, 0x220, 0x234, lbl_801E7520, names + 0x20, 10);
    initPool(base, 0x270, 0x250, 0x264, lbl_801E7510, names + 0x34, 8);
    initPool(base, 0x294, 0x280, 0x288, lbl_801E752C, names + 0x40, 8);
}
