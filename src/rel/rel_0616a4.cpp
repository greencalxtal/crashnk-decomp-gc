// REL unit .text 0x616A4..0x61AB4:
// - fn_1_616A4: destructor of the 0xE0-byte object built by fn_1_61418. Resets
//   the vtable word at +4 to CD38, unregisters from the manager
//   (fn_1_DF84(lbl_1_bss_34B8, self)) when the global state word +0x180 is 1,
//   releases the helper at +0x88 (fn_1_C1EE8(h, -1), then vtable slot +0x2C of
//   *h with h), walks the base vtable words CD54, CD70 and frees the object
//   (fn_80006E00) when the flags argument is > 0. Returns self.
// - fn_1_61774: per-frame integration step (dt = ms / 1000). Unless the state
//   word is 5 / a child at +0x1C blocks it / the table lbl_1_rodata_180 is 0,
//   builds a 4x4 scratch matrix from the orientation quad at +0x70, turns it
//   into an axis through fn_1_5B118, optionally rotates the orientation by
//   0.5 * (+0x80) * dt about that axis (fn_1_5AF9C + fn_1_61AB4, result back
//   to +0x70..+0x7C), integrates the velocity at +0x54 into the position at
//   +0xC (minus its component along the axis unless +0x40/+0x34/+0x36 are
//   set), accumulates dt in +0x44 when +0x40 is set and ticks the helper
//   (fn_1_C26BC(+0x88, ms)).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets and
// float arithmetic; frame layout and register colouring are mwcc's own.
// Notes from the retail disassembly:
// - fn_1_5B118 is called with (matrix at sp+0xE0, axis at sp+0x70); the
//   extra register leftovers (r5/r6/f2..f9) are not arguments.
// - axis[3] (sp+0x7C) is read before it is written by retail (it holds
//   whatever fn_1_5B118 leaves in it, otherwise stack garbage).
// - the matrix only has [0] = -orientation.w and [4..7] = (x, y, z, 1.0)
//   written; the rest is uninitialised stack in retail too.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define FLT(p, off) (*(float*)((u8*)(p) + (off)))

extern "C" {
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_34B8;
extern const u8 lbl_1_rodata_180[];
extern char lbl_1_data_CD38;
extern char lbl_1_data_CD54;
extern char lbl_1_data_CD70;
extern void fn_1_DF84(void* manager, void* obj);
extern void fn_1_C1EE8(void* helper, s32 flag);
extern void fn_1_C26BC(void* helper, u32 ms);
extern void fn_80006E00(void* p);
extern void fn_1_5B118(float* matrix, float* axis);
extern void fn_1_5AF9C(float* out, float* matrix, float* rotation);
extern void fn_1_61AB4(float* out, const float* in);
extern double cos(double x);
extern double sin(double x);
}

extern "C" void* fn_1_616A4(void* self, s16 flags) {
    if (self != 0) {
        PTR(self, 0x4) = &lbl_1_data_CD38;
        if (S32(lbl_1_bss_28B0, 0x180) == 1) {
            fn_1_DF84(lbl_1_bss_34B8, self);
        }
        void* helper = PTR(self, 0x88);
        fn_1_C1EE8(helper, -1);
        ((void (*)(void*, void*))(*(void***)(*(void**)helper))[0x2C / 4])(*(void**)helper, helper);
        PTR(self, 0x4) = &lbl_1_data_CD54;
        PTR(self, 0x4) = &lbl_1_data_CD70;
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}

extern "C" void fn_1_61774(void* self, u32 ms) {
    float rot[16];     // sp+0xC0 (rotation: [0] = cos, [4..7] = axis * sin)
    float mat[16];     // sp+0xE0 (orientation matrix)
    float tmp[16];     // sp+0xA0 (fn_1_5AF9C scratch out)
    float axis[4];     // sp+0x70
    float res[4];      // sp+0x3C
    float step[3];     // sp+0x58

    if (S32(lbl_1_bss_28B0, 0x180) == 5) return;
    void* child = PTR(self, 0x1C);
    if (child != 0 && U8(child, 0x84) != 0) return;
    if (lbl_1_rodata_180[S32(lbl_1_bss_28B0, 0x24C)] == 0) return;

    float dt = (float)ms / 1000.0f;

    axis[0] = 0.0f;
    axis[1] = 0.0f;
    axis[2] = 1.0f;

    float qx = FLT(self, 0x70);
    float qy = FLT(self, 0x74);
    float qz = FLT(self, 0x78);
    mat[0] = -FLT(self, 0x7C);
    mat[4] = qx;
    mat[5] = qy;
    mat[6] = qz;
    mat[7] = 1.0f;
    fn_1_5B118(mat, axis);

    if (U8(self, 0x30) == 0) {
        float half = 0.5f * (FLT(self, 0x80) * dt);
        rot[0] = (float)cos((double)half);
        rot[4] = axis[0];
        rot[5] = axis[1];
        rot[6] = axis[2];
        rot[7] = axis[3];
        float s = (float)sin((double)half);
        rot[4] = rot[4] * s;
        rot[5] = rot[5] * s;
        rot[6] = rot[6] * s;
        fn_1_5AF9C(tmp, mat, rot);
        fn_1_61AB4(res, mat);
        FLT(self, 0x70) = res[0];
        FLT(self, 0x74) = res[1];
        FLT(self, 0x78) = res[2];
        FLT(self, 0x7C) = res[3];
    }

    float vx = FLT(self, 0x54) * dt;
    float vy = FLT(self, 0x58) * dt;
    float vz = FLT(self, 0x5C) * dt;
    step[0] = vx;
    step[1] = vy;
    step[2] = vz;
    if (U8(self, 0x40) == 0 && U8(self, 0x34) == 0 && U8(self, 0x36) == 0) {
        float d = vz * axis[2] + (vx * axis[0] + vy * axis[1]);
        step[0] = vx - axis[0] * d;
        step[1] = vy - axis[1] * d;
        step[2] = vz - axis[2] * d;
    }
    FLT(self, 0xC) = FLT(self, 0xC) + step[0];
    FLT(self, 0x10) = FLT(self, 0x10) + step[1];
    FLT(self, 0x14) = FLT(self, 0x14) + step[2];
    if (U8(self, 0x40) != 0) {
        FLT(self, 0x44) = FLT(self, 0x44) + dt;
    }
    fn_1_C26BC(PTR(self, 0x88), ms);
}
