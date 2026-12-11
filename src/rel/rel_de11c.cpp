// REL unit .text 0xDE11C..0xDE44C (weapons): item state machine helpers.
// Carved from auto/tu_0dd530.cpp.
//
// fn_1_DE11C finishes an item: if its virtual 0x30 slot says so, clear through
// slot 0x34, run fn_1_DE72C and set the 0xE4 state to 3.
// fn_1_DE184 is the per-frame state select: in game mode 6 it reacts when
// fn_1_7D48C reports 10 (set mode 4, virtual 0x2C); otherwise it ignores the
// item while any of the four 0xE8..0xEB flags is set and otherwise advances the
// 0xE4 state (0: remember the other item at 0xD0; 2: after 0x4B0-0xC0 > 0x12C,
// on the same 0xEC item, either clear state or trigger the 0x2C slot and
// finish).
// fn_1_DE324 is the teardown path for the same states.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_0dd530.s); every call's arguments were
// traced in the asm.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

extern "C" {
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_1E6F0;

void fn_1_DE72C(void* self);
s32 fn_1_7D48C(void* mgr);
void fn_1_7D838(void* mgr, s32 mode);
s32 fn_1_57954(void* obj);
}

struct VTable {
    u8 pad0[0x2C];
    void (*fn2C)(void*, ...);       // 0x2C
    s32 (*fn30)(void*);            // 0x30
    void (*fn34)(void*, s32);      // 0x34
};

struct Other {
    u8 pad0[4];
    VTable* vt;  // 0x4
    u8 pad8[0x34];
    s32 f3C;     // 0x3C
};

struct ItemDE {
    u8 pad0[4];
    VTable* vt;   // 0x4
    u8 pad8[4];
    u8 bC;        // 0xC
    u8 padD[0x77];
    s32 f84;      // 0x84
    u8 pad88[4];
    u8 b8C;       // 0x8C
    u8 pad8D[0x33];
    s32 fC0;      // 0xC0
    u8 padC4[0xC];
    s32 fD0;      // 0xD0
    u8 padD4[0x10];
    s32 fE4;      // 0xE4
    u8 bE8;       // 0xE8
    u8 bE9;       // 0xE9
    u8 bEA;       // 0xEA
    u8 bEB;       // 0xEB
    s32 fEC;      // 0xEC
};

struct StateMgr {
    u8 pad0[0x54];
    s32 mode;  // 0x54
};

extern "C" {

void fn_1_DE11C(ItemDE* self) {
    if (self->vt->fn30(self)) {
        self->vt->fn34(self, 0);
        fn_1_DE72C(self);
        self->fE4 = 3;
    }
}

void fn_1_DE184(ItemDE* self, Other* other) {
    if ((*(StateMgr**)&lbl_1_bss_27C0)->mode == 6) {
        if (fn_1_7D48C(*(void**)&lbl_1_bss_1E6F0) == 10) {
            fn_1_7D838(*(void**)&lbl_1_bss_1E6F0, 4);
            self->vt->fn2C(self);
        }
        return;
    }
    if (fn_1_57954(other) != 0) {
        if (self->bEA || self->bEB || self->bE8 || self->bE9) return;
    }
    switch (self->fE4) {
    case 0:
        if (self->f84 != 0 && other == (Other*)self->fEC)
            self->fD0 = 0;
        else
            self->fD0 = (s32)other;
        break;
    case 2:
        if (0x4B0 - self->fC0 <= 0x12C) break;
        if (other != (Other*)self->fEC) break;
        if (self->bE9) {
            self->fD0 = (s32)other;
            self->fE4 = 0;
            break;
        }
        if (self->bE8) break;
        other->vt->fn2C(other, 1, 0);
        self->b8C = 0;
        self->bC = 1;
        fn_1_DE72C(self);
        self->fE4 = 3;
        break;
    }
}

void fn_1_DE324(ItemDE* self, Other* other) {
    if (self->fE4 == 1 || self->fE4 == 3) return;
    if (self->fE4 == 0 && self->f84 != 0 && self->vt->fn30(self)) {
        self->vt->fn34(self, 0);
        fn_1_DE72C(self);
        if (other->f3C != 5) other->vt->fn34(other, 0);
        self->fE4 = 3;
        return;
    }
    if (self->vt->fn30(self)) {
        self->vt->fn34(self, 0);
        fn_1_DE72C(self);
        if (other->f3C != 5) other->vt->fn34(other, 0);
        self->fE4 = 3;
    }
}

}  // extern "C"
