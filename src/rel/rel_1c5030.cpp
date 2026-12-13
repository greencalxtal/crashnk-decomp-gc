// REL unit .text 0x1C5030..0x1C50A0 (from tu_1c5030).
//
// fn_1_1C5030(self): fn_80148334(self); zero words at +0x3C..+0x5C,
//   +0x28,+0x2C,+0x30 (in that retail order); -1 at +0x60,+0x64;
//   0 at +0x68.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

struct Self {
    char pad0[0x28];
    u32 f28;        // 0x28
    u32 f2C;        // 0x2C
    u32 f30;        // 0x30
    char pad34[8];
    u32 f3C;        // 0x3C
    u32 f40;
    u32 f44;
    u32 f48;
    u32 f4C;
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5C;        // 0x5C
    u32 f60;        // 0x60
    u32 f64;        // 0x64
    u32 f68;        // 0x68
};

extern "C" {
void fn_80148334(void* self);
}

extern "C" void fn_1_1C5030(Self* self) {
    fn_80148334(self);
    self->f3C = 0;
    self->f40 = 0;
    self->f44 = 0;
    self->f48 = 0;
    self->f4C = 0;
    self->f50 = 0;
    self->f54 = 0;
    self->f58 = 0;
    self->f5C = 0;
    self->f28 = 0;
    self->f2C = 0;
    self->f30 = 0;
    self->f60 = 0xFFFFFFFF;
    self->f64 = 0xFFFFFFFF;
    self->f68 = 0;
}
