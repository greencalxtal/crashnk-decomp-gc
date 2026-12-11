// REL unit .text 0xD3228..0xD3504 (weapons: projectile collision dispatch).
//
// fn_1_D3228 reacts to another object's state: state 5 checks the squared
// distance to its +0x40 target against 900.0f and calls vtable slot 0x40 with
// the target, or 0x30/0x34; states 3, 4 and 0xE call slot 0x40 when the target
// exists. fn_1_D3350 dispatches through the lbl_1_bss_27C0 manager (state 6
// goes through the lbl_1_bss_1E6F0 interface and slot 0x2C, otherwise
// 0x30/0x34 and the fn_1_7C30C/fn_1_AECE4/fn_1_AED24 lookup on the +0x80
// object). fn_1_D3464 runs the fn_1_D0128 base write and writes the +0xD0 bit.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0d3228.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Vtbl {
    u8 pad0[0x2C];
    void (*fn2C)(void*);              // 0x2C
    u8 (*fn30)(void*);                // 0x30
    void (*fn34)(void*, s32);         // 0x34
    u8 pad38[8];
    void (*fn40)(void*, void*);       // 0x40
};

struct Obj {
    u8 pad0[4];
    Vtbl* vt;      // 0x04
    u8 pad8[0xD0 - 8];
    u8 bD0;        // 0xD0
};

struct Other {
    u8 pad0[0x10];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
    u8 pad1C[0x3C - 0x1C];
    s32 state;     // 0x3C
    u8* target;    // 0x40
    u8 pad44[0x80 - 0x44];
    void* p80;     // 0x80
};

struct Target {
    u8 pad0[0x10];
    f32 x;         // 0x10
    f32 y;         // 0x14
    f32 z;         // 0x18
};

struct Mgr {
    u8 pad0[0x54];
    s32 state;     // 0x54
};

struct Stream {
    u32 pad0;
    u8* data;      // 0x04
    u32 cap;       // 0x08
    u8 padC[4];
    u32 bit;       // 0x10
};

extern "C" {
extern Mgr* lbl_1_bss_27C0;
extern void* lbl_1_bss_1E6F0;
extern void* lbl_1_bss_1E0A4;
extern f32 lbl_1_rodata_15664;

s32 fn_1_7D48C(void* self);
void fn_1_7D838(void* self, s32 arg);
s32 fn_1_7C30C(void* self, void* arg, u8 flag);
u8 fn_1_AECE4(void* a, void* b);
void fn_1_AED24(void* a, void* b, s32 c);
void fn_1_D0128(void* self, void* stream);

void fn_1_D3228(Obj* self, Other* other) {
    switch (other->state) {
    case 5: {
        Target* target = (Target*)other->target;
        if (target != 0) {
            f32 dx = other->x - target->x;
            f32 dy = other->y - target->y;
            f32 dz = other->z - target->z;
            if (dz * dz + (dx * dx + dy * dy) < lbl_1_rodata_15664)
                self->vt->fn40(self, target);
            else if (self->vt->fn30(self) != 0)
                self->vt->fn34(self, 0);
        }
        break;
    }
    case 3:
    case 4:
    case 0xE:
        if (other->target != 0)
            self->vt->fn40(self, other->target);
        break;
    }
}

void fn_1_D3350(Obj* self, Other* other) {
    if (lbl_1_bss_27C0->state == 6) {
        if (fn_1_7D48C(lbl_1_bss_1E6F0) == 0xA) {
            fn_1_7D838(lbl_1_bss_1E6F0, self->bD0 != 0 ? 3 : 2);
            self->vt->fn2C(self);
        }
    } else if (self->vt->fn30(self) != 0) {
        self->vt->fn34(self, 0);
        void* p = other->p80;
        void* found = (void*)fn_1_7C30C(lbl_1_bss_1E0A4, other, self->bD0);
        if (fn_1_AECE4(p, found) != 0)
            fn_1_AED24(p, found, 1);
    }
}

void fn_1_D3464(Obj* self, Stream* s) {
    fn_1_D0128(self, s);
    u32 bit = s->bit;
    if (bit + 1 <= s->cap) {
        s->bit = bit + 1;
        if (self->bD0 != 0)
            s->data[bit >> 3] |= 1 << (bit & 7);
        else
            s->data[bit >> 3] &= ~(1 << (bit & 7));
    }
}
}
