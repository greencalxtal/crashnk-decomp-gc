// REL unit .text 0x5AA48..0x5AEF0 (hot census function, "Unidentified race
// code"): per-frame kart update.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_5AA48: same field copies, speed factor, quaternion rotation update,
//   projection and the fn_1_5B180 call; mwcc schedules the big float
//   expression tree and colours the many temporaries differently.
//
// Struct fields are offsets verified from the retail disassembly.  The
// engine's quaternion is 0x20 bytes: w at +0, pad, x/y/z at +0x10/14/18 and a
// fourth lane at +0x1C (fn_1_5B004 and fn_1_5AEF0 read the same layout).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define F(p, off) (*(f32*)((u8*)(p) + (off)))
#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))

struct Quat {
    f32 w;      // 0x00
    u8 pad[0xC];
    f32 x;      // 0x10
    f32 y;      // 0x14
    f32 z;      // 0x18
    f32 w2;     // 0x1C
};

extern "C" void* lbl_1_bss_84C0;
extern "C" void fn_1_5AEF0(f32* out, const f32* in);
extern "C" void fn_1_5AF9C(f32* out, f32* vector, f32* other);
extern "C" void fn_1_5B118(s32 a, void* out);
extern "C" void fn_1_5B180(void* self, void* arg1, void* arg2, void* arg3,
                           void* arg4, void* arg5, void* arg6);
extern "C" f32 cos(f32 x);
extern "C" f32 sin(f32 x);

extern "C" void fn_1_5AA48(void* self_) {
    u8* self = (u8*)self_;
    u8* src = *(u8**)(self + 8);

    if (U32(self, 0xCD8) == 0) {
        F(self, 0x58) = F(src, 0x0C);
        F(self, 0x5C) = F(src, 0x10);
        F(self, 0x60) = F(src, 0x14);
        F(self, 0x64) = F(src, 0x70);
        F(self, 0x68) = F(src, 0x74);
        F(self, 0x6C) = F(src, 0x78);
        F(self, 0x70) = F(src, 0x7C);
        F(self, 0x74) = F(src, 0x54);
        F(self, 0x78) = F(src, 0x58);
        F(self, 0x7C) = F(src, 0x5C);
        F(self, 0x80) = F(src, 0x80);
        U8(self, 0x8E7) = U8(src, 0x28);
        return;
    }

    if (U8(self, 0x84) != 0) {
        F(self, 0x58) = F(src, 0x0C);
        F(self, 0x5C) = F(src, 0x10);
        F(self, 0x60) = F(src, 0x14);
        F(self, 0x64) = F(src, 0x70);
        F(self, 0x68) = F(src, 0x74);
        F(self, 0x6C) = F(src, 0x78);
        F(self, 0x70) = F(src, 0x7C);
    } else {
        void* g = *(void**)((u8*)lbl_1_bss_84C0 + 4);
        f32 speed = (f32)U32(g, 8) / 1000.0f;

        Quat qE0;
        Quat q150;
        Quat q130;
        Quat q110;
        Quat qB0;

        qE0.w = 0.0f;
        qE0.x = 0.0f;
        qE0.y = 1.0f;

        q150.w = -F(self, 0x70);
        q150.x = F(self, 0x64);
        q150.y = F(self, 0x68);
        q150.z = F(self, 0x6C);
        q150.w2 = 1.0f;

        fn_1_5B118((s32)&q150, &qE0);

        if (U8(src, 0x30) == 0) {
            f32 angle = 0.5f * (F(self, 0x80) * speed);
            f32 c = cos(angle);
            f32 s = sin(angle);
            q130.w = c;
            q130.x = qE0.w * s;
            q130.y = qE0.x * s;
            q130.z = qE0.y * s;
            q130.w2 = qE0.z;
            fn_1_5AF9C((f32*)&q110, (f32*)&q150, (f32*)&q130);
            fn_1_5AEF0((f32*)&qB0, (const f32*)&q150);
            F(self, 0x64) = qB0.w;
            F(self, 0x68) = qB0.x;
            F(self, 0x6C) = qB0.y;
            F(self, 0x70) = qB0.z;
        }

        f32 v0 = F(self, 0x74) * speed;
        f32 v1 = F(self, 0x78) * speed;
        f32 v2 = F(self, 0x7C) * speed;

        if (U8(src, 0x40) == 0 && U8(src, 0x34) == 0 && U8(src, 0x36) == 0) {
            f32 dot = (v2 * qE0.y) + ((v0 * qE0.w) + (v1 * qE0.x));
            v0 -= qE0.w * dot;
            v1 -= qE0.x * dot;
            v2 -= qE0.y * dot;
        }

        F(self, 0x58) = F(self, 0x58) + v0;
        F(self, 0x5C) = F(self, 0x5C) + v1;
        F(self, 0x60) = F(self, 0x60) + v2;

        f32 pos98[3];
        f32 pos8C[3];
        f32 quat7C[4];
        f32 quat6C[4];
        pos98[0] = F(src, 0x0C);
        pos98[1] = F(src, 0x10);
        pos98[2] = F(src, 0x14);
        pos8C[0] = F(self, 0x58);
        pos8C[1] = F(self, 0x5C);
        pos8C[2] = F(self, 0x60);
        quat7C[0] = F(src, 0x70);
        quat7C[1] = F(src, 0x74);
        quat7C[2] = F(src, 0x78);
        quat7C[3] = F(src, 0x7C);
        quat6C[0] = F(self, 0x64);
        quat6C[1] = F(self, 0x68);
        quat6C[2] = F(self, 0x6C);
        quat6C[3] = F(self, 0x70);
        fn_1_5B180(self, pos98, pos8C, self + 0x58, quat7C, quat6C, self + 0x64);
    }

    F(self, 0x74) = F(src, 0x54);
    F(self, 0x78) = F(src, 0x58);
    F(self, 0x7C) = F(src, 0x5C);
    F(self, 0x80) = F(src, 0x80);
    U8(self, 0x8E7) = U8(src, 0x28);
}
