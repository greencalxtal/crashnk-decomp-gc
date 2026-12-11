// REL unit .text 0x236D8..0x23A54 (hot census, "Input and controls"):
// per-port rumble/audio slots (0x54-byte entries) and their controller
// handles.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same slot arithmetic,
// handle calls, stack parameter blocks and one-time static guards; register
// colouring differs. Call arguments are traced from the retail asm where m2c
// dropped them (fn_1_23810 really gets self and the slot index).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern "C" {
void fn_1_23C6C(void* p);
void fn_80082D10(void* p, s32 a, s32 b);
void fn_80082ED0(void* a, void* b, void* c, ...);
void fn_80082F9C(void* a, void* b);
void fn_8008306C(void* p);
void fn_80083128(void* p);
void fn_80174B30(s32 a, s32 b);
}

extern u8 lbl_1_bss_76C0[];

// r3 is self (unused): the port comes in r4, the value in f1.
extern "C" void fn_1_236D8(void* self, s32 arg1, f32 f) {
    if (f > 0.0f) {
        fn_80174B30(arg1, 1);
        return;
    }
    fn_80174B30(arg1, 0);
}

extern "C" void fn_1_23874(void* self, void* dst, f32 f);

extern "C" void fn_1_23810(void* self, s32 idx);

extern "C" void fn_1_23720(void* self, s32 idx, f32 f) {
    if (f == 0.0f) {
        fn_1_23810(self, idx);
        return;
    }
    u8* e = (u8*)self + idx * 0x54;
    u8 block[0x18];
    // Retail passes self in r3 (unused) and the block in r4.
    fn_1_23874(self, block, f);
    fn_80082F9C(A<void*>(e, 0x48), block);
    if (A<u8>(e, 0x4C) == 0) {
        A<u8>(e, 0x4C) = 1;
        fn_8008306C(A<void*>(e, 0x48));
    }
}

extern "C" void fn_1_237A8(void* self, s32 idx, f32 f1, f32 f2) {
    u8* e = (u8*)self + idx * 0x54;
    if (A<u8>(e, 0x2C) != 0) {
        A<u8>(e, 0x30) = 1;
        A<f32>(e, 0x34) = f1;
        A<f32>(e, 0x38) = f2;
    }
}

extern "C" void fn_1_237D0(s32 idx, u8 flag) {
    if (flag != 0) {
        fn_80174B30(idx, 2);
        return;
    }
    fn_80174B30(idx, 0);
}

extern "C" void fn_1_23810(void* self, s32 idx) {
    u8* e = (u8*)self + idx * 0x54;
    if (A<u8>(e, 0x4C) != 0) {
        A<u8>(e, 0x4C) = 0;
        fn_80083128(A<void*>(e, 0x48));
    }
}

extern "C" void fn_1_23850(void* self, s32 idx, s8 arg2) {
    u8* e = (u8*)self + idx * 0x54;
    if (A<u8>(e, 0x2C) != 0) {
        A<u8>(e, 0x3C) = 1;
        A<u8>(e, 0x3D) = arg2;
    }
}

extern "C" void fn_1_23874(void* self, void* dst, f32 f) {
    A<u8>(dst, 0x00) = 2;
    A<s32>(dst, 0x04) = -1;
    A<u8>(dst, 0x0C) = (s8)(255.0f * f);
    A<s16>(dst, 0x0E) = 0x5A;
    A<s16>(dst, 0x10) = 0x32;
    A<s16>(dst, 0x12) = 0;
    A<s16>(dst, 0x14) = 0;
}

extern "C" void fn_1_238C8(void* self, s32 idx) {
    u8* e = (u8*)self + idx * 0x54;
    u8 block[0x18];
    A<s16>(block, 0x1C - 0x08) = 0;
    A<u8>(block, 0x00) = 2;
    A<s32>(block, 0x04) = -1;
    A<u8>(block, 0x0C) = 0xFF;
    A<s16>(block, 0x0E) = 0x5A;
    A<s16>(block, 0x10) = 0x32;
    A<s16>(block, 0x12) = 0;
    A<s16>(block, 0x14) = 0;
    fn_80082ED0(A<void*>(e, 0x44), B(e, 0x48), block, 0x5A, 0xFF);
    A<u8>(e, 0x4C) = 0;
    A<u8>(block, 0x00) = 7;
    A<s32>(block, 0x04) = -1;
    A<s32>(block, 0x08) = 0;
    if (A<s8>(lbl_1_bss_76C0, 0x554) == 0) {
        A<s32>(lbl_1_bss_76C0, 0x550) = 0;
        A<u8>(lbl_1_bss_76C0, 0x554) = 1;
    }
    if (A<s8>(lbl_1_bss_76C0, 0x55C) == 0) {
        A<s32>(lbl_1_bss_76C0, 0x558) = 0;
        A<u8>(lbl_1_bss_76C0, 0x55C) = 1;
    }
    if (A<s8>(lbl_1_bss_76C0, 0x564) == 0) {
        A<s32>(lbl_1_bss_76C0, 0x560) = 0x96;
        A<u8>(lbl_1_bss_76C0, 0x564) = 1;
    }
    if (A<s8>(lbl_1_bss_76C0, 0x56C) == 0) {
        A<s32>(lbl_1_bss_76C0, 0x568) = 0x7D;
        A<u8>(lbl_1_bss_76C0, 0x56C) = 1;
    }
    u8* e2 = (u8*)self + idx * 0x54;
    A<u8>(block, 0x0C) = (u8)A<s32>(lbl_1_bss_76C0, 0x550);
    A<u8>(block, 0x0D) = (u8)A<s32>(lbl_1_bss_76C0, 0x558);
    A<u8>(block, 0x0E) = (u8)A<s32>(lbl_1_bss_76C0, 0x560);
    A<u8>(block, 0x0F) = (u8)A<s32>(lbl_1_bss_76C0, 0x560);
    A<s16>(block, 0x10) = (s16)A<s32>(lbl_1_bss_76C0, 0x568);
    A<s16>(block, 0x12) = (s16)A<s32>(lbl_1_bss_76C0, 0x568);
    fn_80082ED0(A<void*>(e2, 0x44), B(e, 0x50), block, A<s32>(lbl_1_bss_76C0, 0x558));
    fn_8008306C(A<void*>(e2, 0x50));
    fn_80082D10(A<void*>(e2, 0x44), 3, 0xFF);
}

extern "C" void fn_1_23A28(void* self) {
    A<u8>(self, 0x158) = 1;
    fn_1_23C6C(B(self, 0x159));
}
