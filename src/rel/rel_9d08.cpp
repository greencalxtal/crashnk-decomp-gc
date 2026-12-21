// REL unit .text 0x9D08..0x9E40 (was auto/tu_009d08): two field-copy
// helpers over one record. fn_1_9D08 shifts +4 -> +0xC and +8 -> +4;
// fn_1_9D1C copies the head block +4..+0x44 to +0x8C..+0xCC, then moves
// +0x48..+0x88 down to +4..+0x44 (in that order, so the head is read first).
//
// Field names are offsets only: the record type is not known yet. Words are
// lwz/stw (s32), byte fields lbz/stb (u8), with the gaps the compiler pads.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Rec {
    char pad0[4];
    int f04, f08, f0C, f10, f14, f18, f1C, f20, f24, f28, f2C, f30;
    unsigned char f34;
    int f38;
    unsigned char f3C, f3D;
    int f40;
    unsigned char f44;
    int f48, f4C, f50, f54, f58, f5C, f60, f64, f68, f6C, f70, f74;
    unsigned char f78;
    int f7C;
    unsigned char f80, f81;
    int f84;
    unsigned char f88;
    int f8C, f90, f94, f98, f9C, fA0, fA4, fA8, fAC, fB0, fB4, fB8;
    unsigned char fBC;
    int fC0;
    unsigned char fC4, fC5;
    int fC8;
    unsigned char fCC;
};

extern "C" void fn_1_9D08(Rec* self) {
    self->f0C = self->f04;
    self->f04 = self->f08;
}

extern "C" void fn_1_9D1C(Rec* self) {
    self->f8C = self->f04;
    self->f90 = self->f08;
    self->f94 = self->f0C;
    self->f98 = self->f10;
    self->f9C = self->f14;
    self->fA0 = self->f18;
    self->fA4 = self->f1C;
    self->fA8 = self->f20;
    self->fAC = self->f24;
    self->fB0 = self->f28;
    self->fB4 = self->f2C;
    self->fB8 = self->f30;
    self->fBC = self->f34;
    self->fC0 = self->f38;
    self->fC4 = self->f3C;
    self->fC5 = self->f3D;
    self->fC8 = self->f40;
    self->fCC = self->f44;
    self->f04 = self->f48;
    self->f08 = self->f4C;
    self->f0C = self->f50;
    self->f10 = self->f54;
    self->f14 = self->f58;
    self->f18 = self->f5C;
    self->f1C = self->f60;
    self->f20 = self->f64;
    self->f24 = self->f68;
    self->f28 = self->f6C;
    self->f2C = self->f70;
    self->f30 = self->f74;
    self->f34 = self->f78;
    self->f38 = self->f7C;
    self->f3C = self->f80;
    self->f3D = self->f81;
    self->f40 = self->f84;
    self->f44 = self->f88;
}
