// REL unit .text 0x1C52D8..0x1C5310 (from tu_1c52d8).
//
// fn_1_1C52D8(self): fn_80058A54(self); self+0x14 = 0; self+0x18 = 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

struct Self {
    char pad0[0x14];
    u32 f14;        // 0x14
    u32 f18;        // 0x18
};

extern "C" {
void fn_80058A54(void* self);
}

extern "C" void fn_1_1C52D8(Self* self) {
    fn_80058A54(self);
    self->f14 = 0;
    self->f18 = 0;
}
