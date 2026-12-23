// REL unit .text 0x1C50D0..0x1C5138 (from tu_1c50d0).
//
// fn_1_1C50D0(self): fn_80148334(self); self+0x24 = 0 (word);
//   self+0x38 = 0 (byte); two empty 4-count ctr loops; self+0x58 = 0;
//   self+0x5C = 0; a third empty 4-count ctr loop. (Same shape as
//   rel_1c4f48 with one more trailing empty loop.)
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Self {
    char pad0[0x24];
    u32 f24;        // 0x24
    char pad28[0x10];
    u8 f38;         // 0x38
    char pad39[0x1F];
    u32 f58;        // 0x58
    u32 f5C;        // 0x5C
};

extern "C" {
void fn_80148334(void* self);
}

extern "C" void fn_1_1C50D0(Self* self) {
    s32 n;

    fn_80148334(self);
    self->f24 = 0;
    self->f38 = 0;
    for (n = 0; n < 4; n++) {
    }
    for (n = 0; n < 4; n++) {
    }
    self->f58 = 0;
    self->f5C = 0;
    for (n = 0; n < 4; n++) {
    }
}
