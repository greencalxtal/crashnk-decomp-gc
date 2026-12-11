// REL unit .text 0x5B004..0x5B374 (hot census functions, "Unidentified race
// code").
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_5B004: quaternion product with a 0.5 factor; retail keeps the
//   intermediates in f28..f31, mwcc schedules the same expression tree
//   differently.
// - fn_1_5B118: converts four floats through fn_1_17E3C and stores them; the
//   frame layout differs.
// - fn_1_5B180: blend/clamp of two position vectors; same operations, other
//   register allocation.
// Struct fields are offsets verified from the retail disassembly.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

#define F(p, off) (*(f32*)((u8*)(p) + (off)))

struct Bss84C0 {
    u8 pad[4];
    void* at4;
};

struct At8 {
    u8 pad[8];
    f32 f8;
};

extern "C" void* lbl_1_bss_84C0;
extern "C" void fn_1_17E3C(f32* out, s32 a, void* b);
extern "C" void fn_800AB678(void* a, void* b, void* c, f32 d);

// r3 = a (in/out), r4 = b (in).
extern "C" void fn_1_5B004(void* a, void* b) {
    f32 f10 = F(a, 0x0);
    f32 f1 = F(a, 0x14);
    f32 f9 = F(a, 0x10);
    f32 f0 = F(a, 0x18);
    f32 f31 = F(b, 0x0);
    f32 f29 = F(b, 0x18);
    f32 f13 = F(b, 0x10);
    f32 f30 = F(b, 0x14);

    f32 f3 = (f10 + f1) * (f31 - f29);
    f32 f4 = (f10 - f1) * (f31 + f29);
    f32 f2 = (f0 + f9) * (f13 + f30);
    f32 f28 = f4 + (f2 + f3);
    f32 f29b = 0.5f * (((f0 - f9) * (f13 - f30)) + f28);

    F(a, 0x0) = (((f0 - f1) * (f30 - f29)) + f29b) - f2;
    F(a, 0x10) = (((f10 + f9) * (f31 + f13)) + f29b) - f28;
    F(a, 0x14) = (((f10 - f9) * (f30 + f29)) + f29b) - f4;
    F(a, 0x18) = (((f31 - f13) * (f0 + f1)) + f29b) - f3;
}

// r3 = a, r4 = out.
extern "C" void fn_1_5B118(s32 a, void* out) {
    f32 tmp[4];
    fn_1_17E3C(tmp, a, out);
    F(out, 0x0) = tmp[0];
    F(out, 0x4) = tmp[1];
    F(out, 0x8) = tmp[2];
    F(out, 0xC) = tmp[3];
}

// r3 = self (unused), r4..r9 = arg1..arg6.
extern "C" void fn_1_5B180(void* self, void* arg1, void* arg2, void* arg3,
                           void* arg4, void* arg5, void* arg6) {
    (void)self;
    F(arg3, 0x0) = F(arg2, 0x0);
    F(arg3, 0x4) = F(arg2, 0x4);
    F(arg3, 0x8) = F(arg2, 0x8);

    f32 temp_f7 = F(arg1, 0x0);
    f32 temp_f6 = F(arg2, 0x0) - temp_f7;
    f32 temp_f5 = F(arg2, 0x4) - F(arg1, 0x4);
    f32 temp_f4 = F(arg2, 0x8) - F(arg1, 0x8);
    F(arg2, 0x0) = temp_f6;
    F(arg2, 0x4) = temp_f5;
    F(arg2, 0x8) = temp_f4;

    if (((temp_f4 * temp_f4) + ((temp_f6 * temp_f6) + (temp_f5 * temp_f5))) > 50.0f) {
        F(arg3, 0x0) = temp_f7;
        F(arg3, 0x4) = F(arg1, 0x4);
        F(arg3, 0x8) = F(arg1, 0x8);
        F(arg6, 0x0) = F(arg4, 0x0);
        F(arg6, 0x4) = F(arg4, 0x4);
        F(arg6, 0x8) = F(arg4, 0x8);
        F(arg6, 0xC) = F(arg4, 0xC);
        return;
    }

    f32 temp_f5_2 = 0.001f * ((At8*)((Bss84C0*)lbl_1_bss_84C0)->at4)->f8;
    f32 var_f6 = 30.0f * temp_f5_2;
    if (var_f6 > 1.0f) {
        var_f6 = 1.0f;
    }
    F(arg1, 0x0) = F(arg1, 0x0) * var_f6;
    f32 temp_f4_2 = 1.0f - var_f6;
    F(arg1, 0x8) = F(arg1, 0x8) * var_f6;
    f32 var_f1 = 12.0f * temp_f5_2;
    F(arg1, 0x4) = F(arg1, 0x4) * var_f6;

    F(arg3, 0x0) = F(arg3, 0x0) * temp_f4_2;
    F(arg3, 0x4) = F(arg3, 0x4) * temp_f4_2;
    F(arg3, 0x8) = F(arg3, 0x8) * temp_f4_2;
    F(arg3, 0x0) = F(arg3, 0x0) + F(arg1, 0x0);
    F(arg3, 0x4) = F(arg3, 0x4) + F(arg1, 0x4);
    F(arg3, 0x8) = F(arg3, 0x8) + F(arg1, 0x8);

    if (var_f1 > 1.0f) {
        var_f1 = 1.0f;
    }
    F(arg6, 0x0) = F(arg5, 0x0);
    F(arg6, 0x4) = F(arg5, 0x4);
    F(arg6, 0x8) = F(arg5, 0x8);
    F(arg6, 0xC) = F(arg5, 0xC);
    fn_800AB678(arg6, arg6, arg4, var_f1);
}
