// REL unit .text 0xC16EC..0xC1EA4 (weapons: item state dispatcher).
//
// fn_1_C16EC is the per-kind update of an item: two flag words at +0x8 and
// +0xC, a bank of countdown timers at +0x10..+0x60, and a mode read from
// owner(+0x4)->+0x78->+0x3E0. For mode 9 or 13 it first services the
// special bits (a fn_1_C1010 setup call when bit 0x80 is clear, then the
// 0x4/0x1/0x80000/0x100000/0x40/0x400/0x200/0x200000 one-shot clears; the
// 0x200 one releases the +0x80/+0x84 pair through fn_1_AEDB0 and resets
// owner+0x168), else only 0x80 is cleared. The common tail decrements each
// timer whose flag is set by the counter value
// lbl_1_bss_84C0->+4->+0x8 and clears both flag words when it reaches 0; the
// 0x200 timer block additionally rebinds +0x88 through fn_1_7C30C and
// fn_1_AECE4/fn_1_AED24 while owner+0x168 differs from the constant.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c16ec.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

struct Sub {
    u8 pad0[8];
    s32 value;     // 0x08
};

struct Counter {
    u8 pad0[4];
    Sub* sub;      // 0x04
};

struct M80 {
    u8 pad0[8];
    s32 unk8;      // 0x08
};

struct X78 {
    u8 pad0[0x3E0];
    s32 mode;      // 0x3E0
};

struct Owner {
    u8 pad0[0x78];
    X78* x78;      // 0x78
    u8 pad7C[4];
    M80* m80;      // 0x80
    u8 pad84[0x9C - 0x84];
    s32 f9C;       // 0x9C
    u8 padA0[0x168 - 0xA0];
    f32 f168;      // 0x168
};

struct Obj {
    u8 pad0[4];
    Owner* owner;  // 0x04
    u32 flags;     // 0x08
    u32 flags2;    // 0x0C
    s32 t10;       // 0x10
    s32 t14;       // 0x14
    s32 t18;       // 0x18
    s32 t1C;       // 0x1C
    s32 t20;       // 0x20
    s32 t24;       // 0x24
    u8 pad28[0x3C - 0x28];
    s32 t3C;       // 0x3C
    s32 t40;       // 0x40
    s32 t44;       // 0x44
    s32 t48;       // 0x48
    s32 t4C;       // 0x4C
    s32 t50;       // 0x50
    s32 t54;       // 0x54
    s32 t58;       // 0x58
    s32 t5C;       // 0x5C
    s32 t60;       // 0x60
    u8 pad64[8];
    s32 f6C;       // 0x6C
    u8 pad70[0x80 - 0x70];
    void* p80;     // 0x80
    void* p84;     // 0x84
    void* p88;     // 0x88
};

extern "C" {
extern Counter* lbl_1_bss_84C0;
extern void* lbl_1_bss_1E0A4;
extern f32 lbl_1_rodata_15328;

void* fn_1_5744C(void*);
void fn_1_C1010(Obj* self, s32 a, void* b, s32 c);
void fn_1_AEDB0(void* a, void* b, void* c);
void* fn_1_7C30C(void* a, void* b, s32 c);
u8 fn_1_AECE4(void* a, void* b);
void fn_1_AED24(void* a, void* b, s32 c);

// The tail blocks all have the same shape: if the flag is set, age its
// timer by the counter and clear both flag words once it expires.
#define AGE(mask, field)                          \
    if (self->flags & (mask)) {                    \
        self->field -= count;                     \
        if (self->field <= 0 && (self->flags & (mask))) { \
            self->flags &= ~(mask);                \
            self->flags2 &= ~(mask);               \
        }                                         \
    }

void fn_1_C16EC(Obj* self) {
    s32 mode = self->owner->x78->mode;
    s32 count = ((Sub*)((Counter*)lbl_1_bss_84C0)->sub)->value;

    if (mode == 9 || mode == 0xD) {
        if (!(self->flags & 0x80)) {
            void* p = fn_1_5744C(self->owner);
            fn_1_C1010(self, 7, p, 0);
        }
        if (self->flags & 0x4) {
            self->flags &= ~0x4;
            self->flags2 &= ~0x4;
        }
        if (self->flags & 0x1) {
            self->owner->f9C = 1000;
            self->flags &= ~0x1;
            self->flags2 &= ~0x1;
        }
        if (self->flags & 0x80000) {
            self->flags &= ~0x80000;
            self->flags2 &= ~0x80000;
        }
        if (self->flags & 0x100000) {
            self->flags &= ~0x100000;
            self->flags2 &= ~0x100000;
        }
        if (self->flags & 0x40) {
            self->flags &= ~0x40;
            self->flags2 &= ~0x40;
        }
        if (self->flags & 0x400) {
            self->flags &= ~0x400;
            self->flags2 &= ~0x400;
        }
        if (self->flags & 0x200) {
            self->f6C = 0;
            fn_1_AEDB0(self->owner->m80, self->p80, self->p84);
            self->p80 = 0;
            self->p84 = 0;
            self->owner->f168 = lbl_1_rodata_15328;
            self->flags &= ~0x200;
            self->flags2 &= ~0x200;
        }
        if (self->flags & 0x200000) {
            self->flags &= ~0x200000;
            self->flags2 &= ~0x200000;
        }
    } else {
        if (self->flags & 0x80) {
            self->flags &= ~0x80;
            self->flags2 &= ~0x80;
        }
    }

    if ((self->flags & 0x1) && !(self->flags2 & 0x1)) {
        self->t10 -= count;
        if (self->t10 <= 0 && (self->flags & 0x1)) {
            self->flags &= ~0x1;
            self->flags2 &= ~0x1;
        }
    }
    AGE(0x2, t14);
    AGE(0x4, t18);
    AGE(0x8, t1C);
    AGE(0x10, t20);
    AGE(0x20, t24);
    AGE(0x400, t3C);
    AGE(0x800, t40);

    if (self->flags & 0x200) {
        if (self->owner->f168 == lbl_1_rodata_15328) {
            self->f6C = 0;
            fn_1_AEDB0(self->owner->m80, self->p80, self->p84);
            self->p80 = 0;
            self->p84 = 0;
            self->owner->f168 = lbl_1_rodata_15328;
            self->flags &= ~0x200;
            self->flags2 &= ~0x200;
        } else if (self->owner->m80->unk8 == 0) {
            void* old = self->p88;
            void* found = old;
            for (s32 i = 0; i < 10; i++) {
                found = fn_1_7C30C(lbl_1_bss_1E0A4, self->owner, 0);
                self->p88 = found;
                if (found != old)
                    break;
            }
            if (fn_1_AECE4(self->owner->m80, found))
                fn_1_AED24(self->owner->m80, found, 1);
        }
    }
    AGE(0x2000, t44);
    AGE(0x4000, t48);
    AGE(0x8000, t4C);
    AGE(0x10000, t50);
    AGE(0x20000, t54);
    AGE(0x40000, t58);
    AGE(0x80000, t5C);
    AGE(0x100000, t60);
}
}
