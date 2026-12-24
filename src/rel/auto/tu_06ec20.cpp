// REL unit .text 0x6EC20..0x6EF4C (auto/tu_06ec20).
//
// fn_1_6EC20 (a, self): registers the three entries of the table at
// lbl_1_data_DFE0 (+8, +0x10, +0x18) on self with ids 0, 1, 2; returns 1.
// fn_1_6EC8C (a, self, flag, b, mode): per-mode setup of the control block at
// self. Mode -1 returns 1; 0/3, 1/4 and 2 select a table index (0, 1, 2);
// any other mode returns 0. With flag != 0 the block is (re)initialised and
// the function returns 1. With flag == 0 the state loop runs once and returns 1.
// Arguments a (r3) and b (r6) are never read.
//
// Retail constant: lbl_1_rodata_14890 (float, passed to fn_1_6C054).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

extern "C" {
int fn_1_184068(void* self, void* name, int arg);
void fn_1_6C054(void*, f32);
void fn_1_6C198(void*, s32, s8, s8, s32);
void fn_1_6C1E8(void*, s32, s8, s8, s32);
s32 fn_1_6C2FC(void*, s32);
void fn_1_6C3D0(void*, s32);
extern u8 lbl_1_data_DFE0[];
extern f32 lbl_1_rodata_14890;
}

// Only the fields this code touches.
struct Ctl {
    u8 pad00[0x8];
    s32 unk08;
    u8 pad0C[0x4];
    s32 unk10;
    u8 pad14[0x8];
    u8 unk1C;
    u8 pad1D[0x2];
    s8 unk1F;
    s8 unk20;
    s8 unk21;
};

extern "C" s32 fn_1_6EC20(void*, void* self) {
    u8* tbl = lbl_1_data_DFE0;
    fn_1_184068(self, tbl + 0x8, 0);
    fn_1_184068(self, tbl + 0x10, 1);
    fn_1_184068(self, tbl + 0x18, 2);
    return 1;
}

// State loop of the control block, run when flag == 0. Retail repeats while
// the loop flag stays set; st == 0 sets unk1C, st == -1 re-arms while unk08 <= 0.
static s32 ctl_loop(Ctl* c) {
    u8 more = 1;
    while (more) {
        s8 st = c->unk1F;
        more = 0;
        if (st == 0) {
            c->unk1C = 1;
        } else if (st == -1) {
            if (c->unk08 <= 0) {
                c->unk1F = 0;
                more = 1;
            }
        }
    }
    return 1;
}

static s32 ctl_init_a(void* self, Ctl* c, u8 flag) {
    if (flag != 0) {
        c->unk1F = -1;
        c->unk21 = 5;
        fn_1_6C3D0(self, 0);
        fn_1_6C1E8(self, 0, c->unk20, c->unk21, 1);
        fn_1_6C054(self, lbl_1_rodata_14890);
        c->unk08 = fn_1_6C2FC(self, 0);
        c->unk10 = 0;
        return 1;
    }
    return ctl_loop(c);
}

extern "C" s32 fn_1_6EC8C(void*, void* self, u8 flag, void*, s8 mode) {
    Ctl* c = (Ctl*)self;

    switch (mode) {
    case -1:
        return 1;
    case 0:
    case 3:
        return ctl_init_a(self, c, flag);
    case 1:
    case 4:
        if (flag != 0) {
            c->unk1F = -1;
            c->unk21 = 5;
            fn_1_6C3D0(self, 0);
            fn_1_6C1E8(self, 1, c->unk20, c->unk21, 1);
            fn_1_6C054(self, lbl_1_rodata_14890);
            c->unk08 = fn_1_6C2FC(self, 1);
            c->unk10 = 0;
            return 1;
        }
        return ctl_loop(c);
    case 2:
        if (flag != 0) {
            c->unk1F = -1;
            c->unk21 = 5;
            fn_1_6C3D0(self, 0);
            fn_1_6C198(self, 2, c->unk20, c->unk21, 1);
            c->unk08 = fn_1_6C2FC(self, 2);
            c->unk10 = 0;
            return 1;
        }
        return ctl_loop(c);
    default:
        return 0;
    }
}
