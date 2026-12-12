// REL unit .text 0x1F4828..0x1F49C4.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).
//
// Per-frame timer pass for a particle-like list. The +0x60 clock grows by dt
// and wraps to 0 past +0x64; for every entry (count +0xC, times at +0x58) whose
// age (+0x6C - entry time) is at least +0x5C, the entry's object from vtable
// slot 0x5C has its +0x54..+0x68 floats cleared, slot 0x60 runs with the age,
// the entry time is set to 1e9 and the index is appended to the +0x54 list
// (+0x50 count). The +0x6C age wraps at 1e9 after fn_1_1F49C4 past +0x68, and
// fn_800CE580 runs with the age while the list has room. Always returns 1.
// Names are local placeholders: only offsets, call targets and constants are
// verified from retail.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
void fn_1_1F49C4(void* self);
void fn_800CE580(void* self, u32 n, s32 zero, void* out, f32 t);
extern f32 lbl_1_rodata_17488;
extern f32 lbl_1_rodata_1748C;
}

struct Vt {
    u8 pad00[0x5C];
    void* (*m5C)(void* self, u32 idx);  // 0x5C
    void (*m60)(void* self, void* item); // 0x60
};

struct Entry {
    u8 pad00[0x54];
    f32 f54;  // 0x54
    f32 f58;
    f32 f5C;
    f32 f60;
    f32 f64;
    f32 f68;
};

struct Obj {
    Vt* vt;        // 0x00
    u8 pad04[0x8];
    u32 count0C;   // 0x0C
    u8 pad10[0x40];
    u32 count50;   // 0x50
    s32* list54;   // 0x54
    f32* times58;  // 0x58
    f32 f5C;       // 0x5C
    f32 f60;       // 0x60
    f32 f64;       // 0x64
    f32 f68;       // 0x68
    f32 f6C;       // 0x6C
};

extern "C" s32 fn_1_1F4828(Obj* self, f32 dt) {
    self->f60 = self->f60 + dt;
    if (self->f60 > self->f64) {
        self->f60 = lbl_1_rodata_17488;
        for (u32 i = 0; i < self->count0C; i++) {
            f32 age = self->f6C - self->times58[i];
            if (age >= self->f5C) {
                Entry* e = (Entry*)self->vt->m5C(self, i);
                f32 zero = lbl_1_rodata_17488;
                e->f54 = zero;
                e->f58 = zero;
                e->f5C = zero;
                e->f60 = zero;
                e->f64 = zero;
                e->f68 = zero;
                self->vt->m60(self, e);
                self->times58[i] = lbl_1_rodata_1748C;
                self->list54[self->count50] = i;
                self->count50 = self->count50 + 1;
            }
        }
    }
    if (self->f6C > self->f68) {
        fn_1_1F49C4(self);
    }
    self->f6C = self->f6C + dt;
    if (self->f6C >= lbl_1_rodata_1748C) {
        self->f6C = lbl_1_rodata_17488;
    }
    if ((u32)self->count50 < self->count0C) {
        f32 sp[2];
        fn_800CE580(self, self->count0C, 0, sp, self->f6C);
    }
    return 1;
}
