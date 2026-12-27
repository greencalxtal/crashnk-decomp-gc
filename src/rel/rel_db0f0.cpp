// REL unit .text 0xDB0F0..0xDB288 (weapons: first function of auto unit
// tu_0db0f0; the rest stays in auto/tu_db288).
//
// fn_1_DB0F0 places a scaled quad against the object at
// lbl_1_bss_60E68->0x74: it builds a rotation from the quaternion q through
// fn_1_17E3C (with the constant vector 15728/15728/15740), scales the result
// by (15760 + scale) and adds the input vector, then asks fn_1_232BAC whether
// the placed quad hits; on a hit it copies the object's 0x40..0x4C block into
// the vector, scales xyz by 15718*scale and adds the object's 0x30..0x38
// origin. The first argument is unused in retail (r3 is overwritten before
// any read). The 0x60-byte aligned frame is one alignas(16) local.
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0db0f0.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef float f32;

struct Vec4 {
    f32 x, y, z, w;
};

struct Quat {
    f32 x, y, z, w;
};

struct Frame {
    f32 f00[4];
    f32 f10[4];
    f32 f20[4];
    f32 f30[4];
};

extern "C" {

extern char lbl_1_bss_60E68[];
extern f32 lbl_1_rodata_15718;
extern f32 lbl_1_rodata_15728;
extern f32 lbl_1_rodata_15740;
extern f32 lbl_1_rodata_15760;

void fn_1_17E3C(Vec4* o, Quat* q, Vec4* v);
int fn_1_232BAC(void* obj, void* a2, void* a3, int a4, int a5);

void fn_1_DB0F0(void* unused, Vec4* vec, Quat* q, f32 scale) {
    Frame fr __attribute__((aligned(16)));
    char* obj = *(char**)(*(char**)lbl_1_bss_60E68 + 0x74);
    Vec4 out;

    fr.f10[0] = lbl_1_rodata_15728;
    fr.f10[1] = lbl_1_rodata_15728;
    fr.f10[2] = lbl_1_rodata_15740;
    fn_1_17E3C(&out, q, (Vec4*)fr.f10);

    {
        f32 f5 = lbl_1_rodata_15760 + scale;
        fr.f30[0] = out.x * f5 + vec->x;
        fr.f30[1] = out.y * f5 + vec->y;
        fr.f30[2] = out.z * f5 + vec->z;
        fr.f30[3] = out.w;
    }

    if (fn_1_232BAC(obj, vec, fr.f30, 0, 0) != 0) {
        f32 s = lbl_1_rodata_15718 * scale;
        vec->x = *(f32*)(obj + 0x40);
        vec->y = *(f32*)(obj + 0x44);
        vec->z = *(f32*)(obj + 0x48);
        vec->w = *(f32*)(obj + 0x4C);
        vec->x *= s;
        vec->y *= s;
        vec->z *= s;
        vec->x += *(f32*)(obj + 0x30);
        vec->y += *(f32*)(obj + 0x34);
        vec->z += *(f32*)(obj + 0x38);
    }
}

}  // extern "C"
