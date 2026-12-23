// REL unit .text 0x1CD990..0x1CDA84 (from tu_1cd990).
//
// fn_1_1CD990(self): fn_1_1CDB88(self); then stores in retail order:
//   +0x24=-1, +0x28/+0x2C/+0x30=0, +0x34=-0x7BA (word), +0x38 =
//   *lbl_1_rodata_171D8 (-1.0f, loaded), +0x3C..+0x5C=0, +0x68=0,
//   +0x60/+0x64=-1, bytes +0x6C/+0x6D/+0x6E=0, release self+0x70,
//   self+0x70=0.
// fn_1_1CDA54(self): self+0x08=0; self+0x0C/+0x10/+0x14 =
//   *(s32*)(lbl_801E6200+0/+4/+8); self+0x18=0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Self {
    char pad0[0x24];
    s32 f24;       // 0x24
    s32 f28;       // 0x28
    s32 f2C;       // 0x2C
    s32 f30;       // 0x30
    s32 f34;       // 0x34
    f32 f38;       // 0x38
    s32 f3C;       // 0x3C
    s32 f40;
    s32 f44;
    s32 f48;
    s32 f4C;
    s32 f50;
    s32 f54;
    s32 f58;
    s32 f5C;       // 0x5C
    s32 f60;       // 0x60
    s32 f64;       // 0x64
    s32 f68;       // 0x68
    u8 f6C;        // 0x6C
    u8 f6D;        // 0x6D
    u8 f6E;        // 0x6E
    char pad6F;
    RefObj* f70;   // 0x70
};

struct Self54 {
    char pad0[8];
    s32 f08;       // 0x08
    s32 f0C;       // 0x0C
    s32 f10;       // 0x10
    s32 f14;       // 0x14
    s32 f18;       // 0x18
};

extern "C" {
extern f32 lbl_1_rodata_171D8;
extern s32 lbl_801E6200[];
void fn_800590E4(void* p);
void fn_1_1CDB88(void* self);
}

static inline void refRelease(RefObj* p) {
    if (p != 0) {
        p->refs = p->refs - 1;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

extern "C" void fn_1_1CD990(Self* self) {
    fn_1_1CDB88(self);
    self->f24 = -1;
    self->f28 = 0;
    self->f2C = 0;
    self->f30 = 0;
    self->f34 = -0x7BA;
    self->f38 = lbl_1_rodata_171D8;
    self->f3C = 0;
    self->f40 = 0;
    self->f44 = 0;
    self->f48 = 0;
    self->f4C = 0;
    self->f50 = 0;
    self->f54 = 0;
    self->f58 = 0;
    self->f5C = 0;
    self->f68 = 0;
    self->f60 = -1;
    self->f64 = -1;
    self->f6C = 0;
    self->f6D = 0;
    self->f6E = 0;
    refRelease(self->f70);
    self->f70 = 0;
}

extern "C" void fn_1_1CDA54(Self54* self) {
    self->f08 = 0;
    self->f0C = lbl_801E6200[0];
    self->f10 = lbl_801E6200[1];
    self->f14 = lbl_801E6200[2];
    self->f18 = 0;
}
