// REL unit .text 0x1F13BC..0x1F1890: the gated register entry
// (fn_1_1F13BC) and the per-record spring update fn_1_1F143C
// (matrix compose through fn_800A66FC/fn_800A82D4, velocity from
// the position delta over dt, the fn_800AD72C offset, double
// Newton rsqrt normalization and the two fan-out loops). Verified
// against the retail disassembly. Type and member names are
// placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;
typedef double f64;

struct Rec13 {
    u8 byte0;         // +0x00
    u8 pad01[3];
    f32 f4;           // +0x04
    f32 f8;           // +0x08
    f32 fC;           // +0x0C
    f32 f10;          // +0x10
    f32 f14;          // +0x14
    f32 f18;          // +0x18
    f32 f1C;          // +0x1C
    f32 f20;          // +0x20
    f32 f24;          // +0x24
};

struct Self13 {
    u8 pad000[0x20];
    u8 byte20;        // +0x20
    u8 pad21[3];
    void* slots24[2]; // +0x24
    u8 pad2C[0x34 - 0x2C];
};

struct Glob340 {
    u8 pad000[0x4C4];
    f32 f4C4;         // +0x4C4
    s8 byte4C8;       // +0x4C8
    u8 pad4C9[3];
    f32 f4CC;         // +0x4CC
    s8 byte4D0;       // +0x4D0
    u8 pad4D1[3];
    f32 f4D4;         // +0x4D4
    s8 byte4D8;       // +0x4D8
};

extern "C" {
void fn_1_1F0EE8(void* a, void* b);
void fn_80112E94(void* a, void* b);
void fn_800A66FC(void* m);
void fn_800A82D4(void* out, void* in, void* c, s32 d, f32 e);
void fn_800AD72C(f32* out, f32* vel, f32* in3, f32 a, f32 b, f32 c);
void fn_1_1F23D8(void* a, f32* b, f32 c);
void fn_1_1F2308(void* a, f32 b);
extern u8 lbl_1_bss_59340[];
}

extern "C" s32 fn_1_1F13BC(Self13* arg0, u32* arg1) {
    if (arg0->byte20 != 0)
        return 0;
    if (*arg1 == 0)
        return 0;
    fn_1_1F0EE8(arg0, arg1);
    if (*arg1 != 0)
        fn_80112E94((void*)*arg1, arg0);
    arg0->byte20 = 1;
    return 1;
}

extern "C" s32 fn_1_1F143C(Self13* arg0, void* arg1, u32 arg2, f32 farg0) {
    Glob340* glob = (Glob340*)lbl_1_bss_59340;
    if (arg0->byte20 == 0)
        return 0;
    f32 matA[16];
    fn_800A66FC(matA);
    f32 matB[16];
    matB[12] = 1.0f;
    matB[10] = 0.0f;
    matB[11] = 0.0f;
    matB[7] = 1.0f;
    matB[8] = 0.0f;
    matB[9] = 0.0f;
    s32 off = (s32)arg2 * 40;
    Rec13* rec = (Rec13*)((char*)arg0 + off + 0x34);
    fn_800A82D4(matB, matA, (char*)arg1 + 0x64, off, 0.0f);
    if (rec->byte0 == 0) {
        rec->f18 = 0.0f;
        rec->f14 = 0.0f;
        rec->f10 = 0.0f;
        rec->f4 = matA[12];
        rec->f8 = matA[13];
        rec->fC = matA[14];
        rec->f24 = 0.0f;
        rec->f20 = 0.0f;
        rec->f1C = 0.0f;
    }
    f32* vel = &matB[13];
    vel[2] = matA[14] - rec->fC;
    vel[1] = matA[13] - rec->f8;
    vel[0] = matA[12] - rec->f4;
    if (farg0 > 0.000001f) {
        f32 inv = 1.0f / farg0;
        vel[0] = vel[0] * inv;
        vel[1] = vel[1] * inv;
        vel[2] = vel[2] * inv;
    } else {
        vel[0] = rec->f10;
        vel[1] = rec->f14;
        vel[2] = rec->f18;
    }
    vel[2] = 0.0f;
    rec->byte0 = 1;
    rec->f4 = matA[12];
    rec->f8 = matA[13];
    rec->fC = matA[14];
    rec->f10 = vel[0];
    rec->f14 = vel[1];
    rec->f18 = vel[2];
    if (glob->byte4C8 == 0) {
        glob->byte4C8 = 1;
        glob->f4C4 = 1.0f;
    }
    if (glob->byte4D0 == 0) {
        glob->byte4D0 = 1;
        glob->f4CC = 2.0f;
    }
    if (glob->byte4D8 == 0) {
        glob->byte4D8 = 1;
        glob->f4D4 = 60.0f;
    }
    vel[0] = vel[0] * glob->f4C4;
    vel[1] = vel[1] * glob->f4C4;
    vel[2] = vel[2] * glob->f4C4;
    fn_800AD72C(&matB[4], vel, &matB[10], vel[1], vel[0], glob->f4C4);
    f32 springX = (matB[4] - rec->f1C) * glob->f4CC;
    f32 springY = (matB[5] - rec->f20) * glob->f4CC;
    f32 springZ = (matB[6] - rec->f24) * glob->f4CC;
    matB[1] = springX;
    matB[2] = springY;
    matB[3] = springZ;
    rec->f1C = rec->f1C + springX * farg0;
    rec->f20 = rec->f20 + springY * farg0;
    rec->f24 = rec->f24 + springZ * farg0;
    f32 len2 = rec->f24 * rec->f24 + (rec->f1C * rec->f1C + rec->f20 * rec->f20);
    f32 len = len2;
    if (len2 > 0.0f) {
        f64 t = __frsqrte(len2);
        t = 0.5 * t * -(((f64)len2 * (t * t)) - 3.0);
        t = 0.5 * t * -(((f64)len2 * (t * t)) - 3.0);
        f32 sp8 = (f32)((f64)len2 * (0.5 * t * -(((f64)len2 * (t * t)) - 3.0)));
        len = sp8;
    }
    f32* unit = &matB[7];
    if (len > 0.000001f) {
        f32 inv = 1.0f / len;
        unit[2] = rec->f24 * inv;
        unit[0] = rec->f1C * inv;
        unit[1] = rec->f20 * inv;
    } else {
        unit[1] = 0.0f;
        unit[0] = 1.0f;
        unit[2] = 0.0f;
    }
    f32 capped = len;
    if (!(capped < glob->f4D4))
        capped = glob->f4D4;
    rec->f1C = unit[0] * capped;
    rec->f20 = unit[1] * capped;
    rec->f24 = unit[2] * capped;
    for (int i = 0; i < 2; i++)
        fn_1_1F23D8(arg0->slots24[i], unit, -capped);
    if (arg2 == 0) {
        for (int i = 0; i < 2; i++)
            fn_1_1F2308(arg0->slots24[i], farg0);
    }
    return 1;
}
