// REL unit .text 0x247BC..0x250E8 (hot census, "Input and controls"):
// controller feedback / rumble state helpers. Every function is hot.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same field updates, float
// accumulators, mode switches and guard statics; register colouring and the
// float compare scheduling differ. The fn_1_6C4B4-style aliasing is not
// used here; every store was traced in the retail asm (tu_0247bc.s).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
template <typename T> static inline T& A(void* p, u32 off) { return *(T*)B(p, off); }

extern u8 lbl_1_bss_7C38[];
extern u8 lbl_1_bss_8000[];
extern u8 lbl_1_bss_7FFD;
extern u8 lbl_1_bss_84C0[];
extern void* lbl_1_bss_28B0;
extern f32 lbl_1_rodata_140B8;
extern f32 lbl_1_rodata_140DC;
extern f32 lbl_1_rodata_140E0;
extern f32 lbl_1_rodata_140E4;
extern f32 lbl_1_rodata_140E8;

// vtable at offset 0 of the argument; mwcc puts the first declared virtual at
// vtable+8, so 13 dummies put v3C at the retail 0x3C.
struct VObject {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual f32 v3C();
};

// vtable at offset 0 of the second interface; 10 dummies put v30 at 0x30.
struct VArg {
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual f32 v30(s32 a);
};

extern "C" void fn_1_247BC(void* self, VObject* arg1) {
    A<f32>(self, 0x9C) = arg1->v3C();
}

extern "C" void fn_1_247FC(u8* out, void* arg1) {
    *out = (u32)A<u32>(lbl_1_bss_28B0, 0x194) <= A<u32>(arg1, 0x14);
}

extern "C" void fn_1_24824(void* self, void* arg1) {
    f32 old = A<f32>(self, 0x10);
    f32 v;
    if (A<u8>(arg1, 0x84) != 0) v = A<f32>(A<void*>(arg1, 0x8D0), 0x498);
    else v = A<f32>(A<void*>(arg1, 8), 0x44);
    A<f32>(self, 0x10) = v;
    if (A<s8>(lbl_1_bss_7C38, 0x86C) == 0) {
        A<u8>(lbl_1_bss_7C38, 0x86C) = 1;
        A<f32>(lbl_1_bss_7C38, 0x868) = lbl_1_rodata_140DC;
    }
    u8 r0 = 0;
    if (A<f32>(self, 0x10) <= 0.0f) {
        if (old >= A<f32>(lbl_1_bss_7C38, 0x868)) r0 = 1;
    }
    u32 flags = A<u32>(A<void*>(A<void*>(arg1, 8), 0x88), 4);
    u32 bit = (flags >> 7) & 1;
    bit ^= 1;
    if (r0 == 0) return;
    if (bit == 0) return;
    if (A<u8>(lbl_1_bss_7C38, 0x3C5) == 0) return;
    u8* tbl = lbl_1_bss_7C38 + 0x3C8;
    s32 n = A<s32>(tbl, 0x374);
    f32 sum = 0.0f;
    for (s32 i = 0; i < n; i++) sum += A<f32>(tbl, 0x2E4 + i * 0xC);
    A<u8>(self, 0x6D) = 0;
    if (A<u8>(self, 0x6C) == 0) {
        A<u8>(self, 0x6C) = 1;
        A<f32>(self, 0x78) = sum;
        A<s32>(self, 0x70) = 0;
        A<f32>(self, 0x74) = 0.0f;
        return;
    }
    if (A<f32>(self, 0x78) <= sum) A<f32>(self, 0x78) = sum;
}

extern "C" void fn_1_24958(void* self, void* arg1, void* arg2, u8 arg3) {
    s32 old = A<s32>(self, 4);
    void* src = A<void*>(arg1, 8);
    s32 mode = A<s32>(src, 0x2C);
    if (arg3 != 0) {
        if (mode == 0x16) {
            A<s32>(self, 4) = 1;
        } else if (mode < 0x16) {
            if (mode < 0xF) {
                A<s32>(self, 4) = 0;
            } else if (A<u32>(A<void*>(src, 0x88), 4) & 4) {
                A<s32>(self, 4) = 0;
            } else {
                A<s32>(self, 4) = 2;
            }
        } else if (mode < 0x18) {
            A<s32>(self, 4) = 2;
        } else {
            A<s32>(self, 4) = 0;
        }
    } else {
        A<s32>(self, 4) = 0;
    }
    if (old == 1 && old != A<s32>(self, 4) && lbl_1_bss_7FFD != 0) {
        f32 sum = 0.0f;
        s32 n = A<s32>(lbl_1_bss_8000, 0x49C);
        for (s32 i = 0; i < n; i++) sum += A<f32>(lbl_1_bss_8000, 0x40C + i * 0xC);
        A<u8>(self, 0x8D) = 0;
        if (A<u8>(self, 0x8C) == 0) {
            A<u8>(self, 0x8C) = 1;
            A<f32>(self, 0x98) = sum;
            A<s32>(self, 0x90) = 0;
            A<f32>(self, 0x94) = 0.0f;
        } else if (A<f32>(self, 0x98) <= sum) {
            A<f32>(self, 0x98) = sum;
        }
    }
    if (A<s32>(self, 4) == 2 && lbl_1_bss_7FFD != 0) {
        f32 sum = 0.0f;
        s32 n = A<s32>(lbl_1_bss_8000, 0x408);
        for (s32 i = 0; i < n; i++) sum += A<f32>(lbl_1_bss_8000, 0x378 + i * 0xC);
        A<u8>(self, 0x7D) = 0;
        if (A<u8>(self, 0x7C) == 0) {
            A<u8>(self, 0x7C) = 1;
            A<f32>(self, 0x88) = sum;
            A<s32>(self, 0x80) = 0;
            A<f32>(self, 0x84) = 0.0f;
            return;
        }
        if (A<f32>(self, 0x88) <= sum) A<f32>(self, 0x88) = sum;
    }
}

extern "C" void fn_1_24B24(void* self, void* arg1, void* arg2) {
    void* src = A<void*>(arg2, 4);
    u8 r0 = 0;
    f32 sum = 0.0f;
    if (A<f32>(src, 0x4C8) > 0.0f &&
        ((A<u32>(A<void*>(A<void*>(arg1, 8), 0x88), 4) >> 7) & 1) == 0) {
        s32 old = A<s32>(self, 0x18);
        A<s32>(self, 0x18) = A<s32>(src, 0x4C0);
        s32 cur = A<s32>(self, 0x18);
        switch (cur) {
        case 0: case 1: case 2: case 3: case 4: case 5:
            if (old != cur) {
                if (lbl_1_bss_7FFD != 0) {
                    s32 n = A<s32>(lbl_1_bss_8000, 0x24C);
                    for (s32 i = 0; i < n; i++) sum += A<f32>(lbl_1_bss_8000, 0x1BC + i * 0xC);
                    A<u8>(self, 0x4D) = 0;
                    if (A<u8>(self, 0x4C) == 0) {
                        A<u8>(self, 0x4C) = 1;
                        A<f32>(self, 0x58) = sum;
                        A<s32>(self, 0x50) = 0;
                        A<f32>(self, 0x54) = 0.0f;
                    } else if (A<f32>(self, 0x58) <= sum) {
                        A<f32>(self, 0x58) = sum;
                    }
                }
                break;
            }
            // unchanged mode: same as below
        case 6: case 7: case 9: case 10: case 11:
            r0 = 1;
            if (old != cur && lbl_1_bss_7FFD != 0) {
                A<u8>(self, 0x5D) = 0;
                if (A<u8>(self, 0x5C) == 0) {
                    A<u8>(self, 0x5C) = 1;
                    A<f32>(self, 0x68) = -1.0f;
                    A<s32>(self, 0x60) = 0;
                    A<f32>(self, 0x64) = 0.0f;
                } else {
                    A<f32>(self, 0x68) = -1.0f;
                }
            }
            break;
        }
    } else {
        A<s32>(self, 0x18) = 0xC;
    }
    if (r0 == 0) A<u8>(self, 0x5C) = 0;
}

extern "C" void fn_1_24CD8(void* self, void* arg1, void* arg2) {
    s32 old8 = A<s32>(self, 8);
    s32 oldC = A<s32>(self, 0xC);
    void* p = A<void*>(arg2, 0x40);
    if (p != 0) {
        A<s32>(self, 8) = A<s32>(p, 4);
        A<s32>(self, 0xC) = A<s32>(p, 8);
    } else {
        A<s32>(self, 8) = 0;
        A<s32>(self, 0xC) = 0;
    }
    if (oldC != A<s32>(self, 0xC) && old8 < 6) {
        if (old8 >= 3 && lbl_1_bss_7FFD != 0) {
            f32 sum = 0.0f;
            s32 n = A<s32>(lbl_1_bss_8000, 0x124);
            for (s32 i = 0; i < n; i++) sum += A<f32>(lbl_1_bss_8000, 0x94 + i * 0xC);
            A<u8>(self, 0x2D) = 0;
            if (A<u8>(self, 0x2C) == 0) {
                A<u8>(self, 0x2C) = 1;
                A<f32>(self, 0x38) = sum;
                A<s32>(self, 0x30) = 0;
                A<f32>(self, 0x34) = 0.0f;
            } else if (A<f32>(self, 0x38) <= sum) {
                A<f32>(self, 0x38) = sum;
            }
        }
    }
    u8 r4 = 0;
    u8 b = A<u8>(A<void*>(arg1, 8), 0x9B);
    if (b != 0 && A<u8>(self, 1) == 0) r4 = 1;
    A<u8>(self, 1) = b;
    if (r4 != 0 && lbl_1_bss_7FFD != 0) {
        f32 sum = 0.0f;
        s32 n = A<s32>(lbl_1_bss_8000, 0x1B8);
        for (s32 i = 0; i < n; i++) sum += A<f32>(lbl_1_bss_8000, 0x128 + i * 0xC);
        A<u8>(self, 0x3D) = 0;
        if (A<u8>(self, 0x3C) == 0) {
            A<u8>(self, 0x3C) = 1;
            A<f32>(self, 0x48) = sum;
            A<s32>(self, 0x40) = 0;
            A<f32>(self, 0x44) = 0.0f;
            return;
        }
        if (A<f32>(self, 0x48) <= sum) A<f32>(self, 0x48) = sum;
    }
}

extern "C" s32 fn_1_24E88(void* self, void* arg1, VArg* arg2) {
    if (A<s8>(lbl_1_bss_7C38, 0x874) == 0) {
        A<u8>(lbl_1_bss_7C38, 0x874) = 1;
        A<f32>(lbl_1_bss_7C38, 0x870) = lbl_1_rodata_140E0;
    }
    f32 v = A<u8>(A<void*>(arg1, 8), 0x32) != 0 ? 0.0f : A<f32>(A<void*>(arg1, 8), 0x3C);
    if (v > A<f32>(lbl_1_bss_7C38, 0x870)) {
        A<f32>(self, 0x14) = 0.0f;
    } else {
        u32 t = A<u32>(A<void*>(*(void**)lbl_1_bss_84C0, 4), 8);
        A<f32>(self, 0x14) += 0.001f * (f32)t;
    }
    if (A<s8>(lbl_1_bss_7C38, 0x87C) == 0) {
        A<u8>(lbl_1_bss_7C38, 0x87C) = 1;
        A<f32>(lbl_1_bss_7C38, 0x878) = lbl_1_rodata_140E4;
    }
    s32 ret = 0;
    f32 r = arg2->v30(0);
    if (r > lbl_1_rodata_140E8 || A<f32>(self, 0x14) < A<f32>(lbl_1_bss_7C38, 0x878)) ret = 1;
    return ret;
}

extern "C" void fn_1_24FC8(void* self, void* arg1, void* arg2, u8 arg3) {
    u8 mode = A<u8>(arg1, 0x84);
    u8 r8 = 1;
    u8 a = mode != 0 ? A<u8>(A<void*>(arg1, 0x8D0), 0x451) : A<u8>(A<void*>(arg1, 8), 0x29);
    if (a == 0) {
        u8 b = mode != 0 ? A<u8>(A<void*>(arg1, 0x8D0), 0x450) : A<u8>(A<void*>(arg1, 8), 0x2A);
        if (b == 0) r8 = 0;
    }
    u8 r6 = (arg3 != 0 && r8 != 0) ? 1 : 0;
    if ((A<f32>(A<void*>(arg2, 4), 0x45C) < 0.1f || r6 != 0) && lbl_1_bss_7FFD != 0) {
        f32 sum = 0.0f;
        s32 n = A<s32>(lbl_1_bss_8000, 0x90);
        for (s32 i = 0; i < n; i++) sum += A<f32>(lbl_1_bss_8000, i * 0xC);
        A<u8>(self, 0x1D) = 0;
        if (A<u8>(self, 0x1C) == 0) {
            A<u8>(self, 0x1C) = 1;
            A<f32>(self, 0x28) = sum;
            A<s32>(self, 0x20) = 0;
            A<f32>(self, 0x24) = 0.0f;
            return;
        }
        if (A<f32>(self, 0x28) <= sum) A<f32>(self, 0x28) = sum;
    }
}
