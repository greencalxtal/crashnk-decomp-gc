// Only .text 0x5C6FC..0x5CA88; the neighbours live in other units.
// REL unit .text 0x5BD04..0x5D324 (hot census functions, "Unidentified race
// code"): race HUD / driver-state update.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_5BD04: same state-machine dispatch, mode-to-slot mapping, timer and
//   widget calls; mwcc lays the many chained switches and the register
//   allocation out differently.
// - fn_1_5C6FC: same mode mapping and widget enable/disable calls; the
//   conditional set is inverted in places.
// - fn_1_5CA88: same speed-based lean accumulator, quaternion reads through
//   fn_1_6C4B4 and the three-vector writes; mwcc colours the float
//   temporaries differently.
// - fn_1_5CDEC: same widget-state priority chain; the branch layout differs.
//
// Offsets, calls and arguments from the retail disassembly (tu_05b378.s).
// fn_1_6C4B4 takes one argument (rel_6c4b4.cpp); the extra float arguments
// m2c prints for it are caller register leftovers.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }

extern "C" {
void* fn_1_4EDD8(void*, s32);
s32 fn_1_4F054(void*, void*, s8);
u8 fn_1_5B798(void*);
void fn_1_5B938(void*);
u8 fn_1_6127C(void*);
void fn_1_6C0D8(void*);
void fn_1_6C160(void*, s32, s32);
void fn_1_6C33C(void*, void*);
u32 fn_1_6C3DC(void*, s32);
void fn_1_6C43C(void*, s32);
void* fn_1_6C4B4(void*);
void fn_1_6C4C0(void*);
void fn_1_6C5CC(void*, f32);
u8 fn_8005A5AC(u32 object, s32 meta);
void fn_800A211C(void*, void*, f32);
void fn_800A6EFC(void*, f32*);
void fn_800A7610(f32*, f32);
void fn_8012DC28(u32, s32);
void fn_8012DCE0(u32);
}

extern s32 lbl_1_bss_12C5C;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_3ECE4;
extern void* lbl_1_bss_730;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_B834;
extern s32 lbl_802420A0;
extern f32 lbl_1_rodata_1468C;
extern f32 lbl_1_rodata_14690;
extern f32 lbl_1_rodata_146D4;

// Race mode -> group slot (0..4), from the retail switch tables.
static s32 mode_slot(s32 mode) {
    switch (mode) {
    case 1: case 2: case 3: case 14: return 0;
    case 4: case 5: case 6: case 13: return 1;
    case 10: case 11: case 12: case 15: return 2;
    case 7: case 8: case 9: case 16: return 3;
    case 17: case 18: case 19: case 20: case 21: case 22:
    case 23: case 24: case 25: case 26: return 4;
    default: return 0;
    }
}

// Race mode -> per-mode index (0..0x19), from the retail switch tables.
static s32 mode_rank(s32 mode) {
    switch (mode) {
    case 1: return 0;
    case 2: return 2;
    case 3: return 3;
    case 14: return 1;
    case 4: return 4;
    case 5: return 5;
    case 6: return 6;
    case 13: return 7;
    case 10: return 8;
    case 11: return 9;
    case 12: return 0xA;
    case 15: return 0xB;
    case 7: return 0xC;
    case 8: return 0xD;
    case 9: return 0xE;
    case 16: return 0xF;
    case 17: return 0x10;
    case 18: return 0x11;
    case 19: return 0x12;
    case 20: return 0x13;
    case 21: return 0x14;
    case 22: return 0x15;
    case 23: return 0x16;
    case 24: return 0x17;
    case 25: return 0x18;
    case 26: return 0x19;
    default: return 0;
    }
}

static void set_widget(void* w, s32 a, s32 b) { fn_1_6C160(w, a, b); }

extern "C" void fn_1_5BD04(void* self_);

extern "C" void fn_1_5C6FC(void* self_) {
    u8* self = (u8*)self_;
    u8* src = *(u8**)B(self, 8);
    void* w = *(void**)B(self, 0x40);
    if (w == 0) return;

    if (*(u8*)B(self, 0x960) != 0) {
        fn_1_6C5CC(w, lbl_1_rodata_146D4);
    }

    u8 mode = *(u8*)B(self, 0xC);
    if (mode_slot(mode) != 4) {
        set_widget(w, *(u8*)B(src, 0x30) != 0 ? 1 : 0, 0);
    } else {
        f32 steer = *(f32*)B(src, 0x4C);
        if (steer > 0.33f) {
            set_widget(w, 4, 0);
        } else if (steer < -0.33f) {
            set_widget(w, 5, 0);
        } else {
            set_widget(w, 3, 0);
        }
    }

    if (*(u8*)B(src, 0x30) != 0) {
        if (mode_slot(mode) != 4) {
            u32 r3 = fn_1_6C3DC(w, 1);
            if (r3 != 0) {
                fn_8012DCE0(r3);
                fn_8012DC28(r3, 0);
            }
        }
    } else {
        if (mode_slot(mode) != 4) {
            u32 r3 = fn_1_6C3DC(w, 1);
            if (r3 != 0) {
                fn_8012DCE0(r3);
                fn_8012DC28(r3, 1);
            }
        }
    }

    if (*(s32*)B(lbl_1_bss_28B0, 0x24C) < 6 && mode_slot(mode) != 4) {
        if (*(u8*)B(src, 0x30) != 0) {
            u8 ok = 0;
            if (*(u8*)B(w, 0x1E) == 1 && *(u8*)B(w, 0x1C) != 0) ok = 1;
            if (ok == 0) {
                *(s32*)B(w, 0x18) = -1;
                set_widget(w, 1, 1);
            }
        } else {
            u8 ok = 0;
            if (*(s8*)B(w, 0x1E) == 0 && *(u8*)B(w, 0x1C) != 0) ok = 1;
            if (ok == 0) {
                *(s32*)B(w, 0x18) = -1;
                set_widget(w, 0, 1);
            }
        }
    }
    fn_1_6C0D8(w);
}

extern "C" void fn_1_5CA88(void* self_, f32 amount);

extern "C" void fn_1_5CDEC(void* self_);
