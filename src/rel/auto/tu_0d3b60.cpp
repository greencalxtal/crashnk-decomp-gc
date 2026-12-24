// main_rel unit .text 0xD3B60-0xD40E8 (weapons): fn_1_D3B60, the item target
// search and move step.
//
// fn_1_D3B60(self): the item at self+0xF4 keeps its target while the target
// is within 1.5 * (world +0x244) of self's position. Otherwise it scans the
// list from fn_1_2D79C (the manager at lbl_967C) for the first record that
// passes the flag/type filter and lies within (world +0x244). Found target:
// self+0xF4 = target, self+0xE0..0xEC = normalised direction to the target's
// transform block, and self+0x10 moves along it by dt * (world +0x240),
// dt = (world 0x84C0 -> +4 -> +8) * 0.001f. Then fn_1_D59E0 runs. Returns 1
// when moved, 0 when no target.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d3b60.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "fake_tgmath.h"

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Obj;

struct Node {
    Node* next;     // 0x0
    u8 pad4[4];
    Obj* item;      // 0x8
};

struct Obj {
    u8 pad00[0x8];
    u8 type8;       // 0x8 (record type)
    u8 pad09[0x7];
    f32 pos[3];     // 0x10..0x18
    u8 pad1C[0x8];
    u8 flag24;      // 0x24
    u8 pad25[0x13];
    u32 flags38;    // 0x38 (record flags)
    u8 pad3C[0x4];
    void* obj40;    // 0x40
    u8 pad44[0x34];
    u8* sub78;      // 0x78
    u8 pad7C[0x8];
    s32 f84;        // 0x84
    u8 pad88[0x48];
    u8 fD0;         // 0xD0
    u8 padD1[0xF];
    f32 dir[4];     // 0xE0..0xEC
    u8 padF0[0x4];
    Obj* target;    // 0xF4
};

// fn_1_2D79C fills an iterator: list, cur node, mask, type byte.
struct Iter {
    void* list;     // 0x0
    Node* cur;      // 0x4
    u32 mask;       // 0x8
    u8 type;        // 0xC
};

extern "C" {
void fn_1_2B4A0(void* out, void* list);
void fn_1_2D79C(void* out, void* manager, int c, u8 d);
void fn_1_D59E0(void* unused, f32* s, void* object);
}

extern void* lbl_1_bss_36990;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_967C;

// Position block of o's target: +0x30..0x3C is the target's x, y, z, w.
static u8* target_pos(Obj* o) {
    u8* a = o->sub78;
    u8* b = *(u8**)(a + 0x2C);
    u8* c = *(u8**)b;
    return *(u8**)(c + 0x94);
}

// Direction from p to the target block d, normalised into dir; dir[3] = target w.
// Returns the distance (0 when the points coincide).
static f32 aim(const f32* p, const u8* d, f32* dir) {
    f32 tx = *(const f32*)(d + 0x30);
    f32 ty = *(const f32*)(d + 0x34);
    f32 tz = *(const f32*)(d + 0x38);
    f32 tw = *(const f32*)(d + 0x3C);
    f32 dx = tx - p[0];
    f32 dy = ty - p[1];
    f32 dz = tz - p[2];
    dir[0] = dx;
    dir[1] = dy;
    dir[2] = dz;
    dir[3] = tw;
    f32 len2 = dz * dz + (dx * dx + dy * dy);
    f32 len = 0.0f;
    if (len2 > 0.0f) {
        len = sqrtf(len2);
    }
    if (len != 0.0f) {
        f32 inv = 1.0f / len;
        dir[0] *= inv;
        dir[1] *= inv;
        dir[2] *= inv;
    }
    return len;
}

extern "C" s32 fn_1_D3B60(void* selfp) {
    Obj* self = (Obj*)selfp;
    if (self->f84 != 0 || self->fD0 == 0) {
        self->target = 0;
        return 0;
    }

    f32 p[3] = {self->pos[0], self->pos[1], self->pos[2]};
    f32 thr = *(f32*)((u8*)lbl_1_bss_3ECE4 + 0x244);
    f32 dir[4];
    Obj* found = 0;

    // Keep the current target while it is close enough (1.5x the radius).
    if (self->target != 0) {
        f32 len = aim(p, target_pos(self->target), dir);
        if (len < 1.5f * thr) {
            found = self->target;
        }
    }

    if (found == 0) {
        Iter it;
        fn_1_2D79C(&it, lbl_1_bss_967C, 4, 0xFF);
        void* end;
        for (;;) {
            fn_1_2B4A0(&end, it.list);
            if ((void*)it.cur == end) {
                break;
            }
            Obj* cand = it.cur->item;
            f32 len = aim(p, target_pos(cand), dir);
            if (len < thr) {
                found = cand;
                break;
            }
            it.cur = it.cur->next;
            // Skip records that fail the mask/type filter (mask -1 disables it).
            for (;;) {
                fn_1_2B4A0(&end, it.list);
                if ((void*)it.cur == end) {
                    break;
                }
                Obj* rec = it.cur->item;
                if (it.mask != 0xFFFFFFFFul && !(it.mask & rec->flags38) &&
                    it.type != rec->type8) {
                    it.cur = it.cur->next;
                    continue;
                }
                break;
            }
        }
    }

    if (found == 0) {
        self->target = 0;
        return 0;
    }

    self->target = found;
    for (int i = 0; i < 4; i++) {
        self->dir[i] = dir[i];
    }

    // Move along dir by dt * speed; dt is the 0x84C0 timer in ms.
    u8* g = *(u8**)((u8*)lbl_1_bss_84C0 + 0x4);
    s32 ticks = *(s32*)(g + 0x8);
    f32 k = (f32)ticks * 0.001f * *(f32*)((u8*)lbl_1_bss_3ECE4 + 0x240);
    self->pos[0] = p[0] + dir[0] * k;
    self->pos[1] = p[1] + dir[1] * k;
    self->pos[2] = p[2] + dir[2] * k;

    fn_1_D59E0(lbl_1_bss_36990, (f32*)self, self->obj40);
    self->flag24 = 0;
    return 1;
}
