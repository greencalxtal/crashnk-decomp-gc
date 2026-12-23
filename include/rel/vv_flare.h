#ifndef REL_VV_FLARE_H
#define REL_VV_FLARE_H

// Shared helpers of the VV corona/sun flare classes (REL .text 0x221930..0x222A28).
// Names are placeholders: only offsets, vtable addresses and call targets are
// verified from the retail code.
#include "rel/vv_particle.h"

typedef float f32;

extern "C" {
void fn_80006FAC(void* arr, void* dtor, u32 size, u32 n);
void fn_80007024(void* arr, void* ctor, void* dtor, u32 size, u32 n);
void fn_8001F2FC(void* field, int v);
void fn_8003A1D4(void* field, f32 v);
void fn_80045A94(void* obj, int v);
void fn_800565F4(void* meta, s32 idx, void* obj);
void* fn_80056688(void* meta, const char* name);
void fn_80056B24(void* fn);
void* fn_8005A4DC(void* obj, int v);
void fn_80071A18(void* field, u32 v);
extern char lbl_1_data_31EB0[];
}

// fn_80056B18 is called with only the meta object set up.
#define META_COUNT(m) (((s32 (*)(void*))fn_80056B18)(m))

// Lazily created handle stored into a meta field.
static inline u32 lazyHandle(u32* g) {
    if (*g == 0) *g = fn_800575B0(lbl_802329D0->f34);
    return *g;
}

// Registry of the meta objects (static local with a guard).
struct Pool5EB70 {
    u8 pad0[0x495];
    u8 flag;    // 0x495
    s8 guard;   // 0x496
    u8 pad497[0x4EC - 0x497];
    Rt* slots[32];  // 0x4EC
};
extern "C" Pool5EB70 lbl_1_bss_5EB70;
static inline void metaOnce5EB70(Pool5EB70* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

// Releases a handle member; the null test on the member address is retail's.
static inline void releaseMember(RefT* m) {
    if (m) {
        Rt* o = m->p;
        if (o) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
}

#define U32_AT(p, off) (*(u32*)((u8*)(p) + (off)))

#endif
