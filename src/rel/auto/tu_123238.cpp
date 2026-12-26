// REL unit .text 0x123238-0x1240DC (fn_1_123238 .. fn_1_124084): post-race
// leaderboard rows. Offsets, vtable slots and call arguments follow the retail
// asm; objects are accessed by byte offset so the layout stays the retail one.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

#define TCALL(T, obj, tab, off) (*(T*)((char*)*(void**)((char*)(obj) + (tab)) + (off)))
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))
#define FLD(T, p, off) (*(T*)((char*)(p) + (off)))

typedef void* (*FnRetPtr)(void*);
typedef void* (*FnAlloc)(void*, u32);
typedef void (*FnObjPtr)(void*, void*);
typedef void (*FnMix)(void*, void*, void*, f32);

extern "C" {
void* fn_1_120B18(void* result, void* object, f32* dims);
void fn_1_120830(void* self, f32* v);
void* fn_1_1240E4(void* self, f32* v, s32 idx);
void* fn_1_11C7B0(void* owner, void* a, void* b);
void* fn_1_9F9C(void* a, void* b);
void fn_1_119C44(void* self, void* a, void* b);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
s32 fn_1_4B4AC(void* a, s32 b);
void fn_1_11C764(void* o, s32 n);
void fn_1_11F828(void* e, f32* pos);
void fn_80112E94(void* a, void* b);
void* fn_801134F8(void* pool);
void fn_800A6EE0(void* m, void* v);
void fn_8014E7E4(void* image, f32* size);
extern void* lbl_1_bss_28B0;
extern void* lbl_1_bss_730;
extern char lbl_1_data_16DB0[];
extern char lbl_1_data_1786C[];
extern f32 lbl_1_rodata_16008;
extern f32 lbl_1_rodata_16018;   // 0.0
extern f32 lbl_1_rodata_16034;
extern f32 lbl_1_rodata_16040;
extern f32 lbl_1_rodata_16054;   // 1.0
extern f32 lbl_1_rodata_160AC;
extern f32 lbl_1_rodata_160B0;
extern f32 lbl_1_rodata_160B4;
extern f32 lbl_1_rodata_160C4;
extern f32 lbl_1_rodata_160CC;
extern f32 lbl_1_rodata_160E4;
extern f32 lbl_1_rodata_160E8;
extern f32 lbl_1_rodata_160EC;
extern f32 lbl_1_rodata_160F0;
}

extern "C" void fn_1_123B14(void* self, f32* v);

// Copies the eight pose floats src+0xC0..0xDC into dst+0x40..0x5C.
static void copy_pose(void* dst, void* src) {
    for (s32 k = 0; k < 8; k++) {
        FLD(f32, dst, 0x40 + 4 * k) = FLD(f32, src, 0xC0 + 4 * k);
    }
}

// Saves o+0x30..0x38, zeroes them, then calls o's vtable slot 0xC with the saved copy.
static void step_pose(void* o) {
    f32 sv[3];
    sv[0] = FLD(f32, o, 0x30);
    sv[1] = FLD(f32, o, 0x34);
    sv[2] = FLD(f32, o, 0x38);
    FLD(f32, o, 0x30) = lbl_1_rodata_16018;
    FLD(f32, o, 0x34) = lbl_1_rodata_16018;
    FLD(f32, o, 0x38) = lbl_1_rodata_16018;
    TCALL(FnObjPtr, o, 4, 0xC)(o, sv);
}

extern "C" void* fn_1_1232BC(void* e, void* self, s32 a4, s32 a5, void* a6, s32 a7, void* a8) {
    char* E = (char*)e;
    char* base = (char*)lbl_1_data_16DB0;
    void* g28 = lbl_1_bss_28B0;

    f32 v20[2];
    if (FLD(s32, g28, 0x180) == 1) {
        v20[0] = FLD(f32, a6, 0x458);
        v20[1] = FLD(f32, a6, 0x45C);
    } else {
        v20[0] = FLD(f32, a6, 0x44);
        v20[1] = FLD(f32, a6, 0x48);
    }
    fn_1_120B18(e, self, v20);
    FLD(void*, E, 0x04) = lbl_1_data_1786C;
    FLD(void*, E, 0x5C) = 0;
    FLD(void*, E, 0xAC) = a6;
    FLD(s32, E, 0xB0) = FLD(s32, g28, 0x178);
    FLD(s32, E, 0xB4) = FLD(s32, E, 0xB0);
    FLD(void*, E, 0xA8) = 0;
    FLD(s32, E, 0x20) = a7;
    FLD(void*, E, 0xBC) = a8;
    FLD(void*, E, 0xB8) = 0;
    FLD(void*, E, 0xCC) = 0;
    FLD(void*, E, 0xC8) = 0;

    void* pool = FLD(void*, lbl_1_bss_730, 0x58);
    FLD(void*, E, 0x5C) = fn_801134F8(pool);
    fn_80112E94(FLD(void*, E, 0x5C), FLD(void*, E, 0x48));

    if (FLD(s32, g28, 0x4C) > 2) {
        FLD(s32, E, 0xB4) = FLD(s32, E, 0xB0);
        FLD(s32, E, 0xB0) = 3;
        if (FLD(s32, E, 0xB4) > FLD(s32, E, 0xB0)) {
            f32 v18[2];
            v18[0] = lbl_1_rodata_160CC;
            v18[1] = lbl_1_rodata_160CC;
            FLD(void*, E, 0xC8) = fn_1_1240E4(self, v18, 0);
            void* it = FLD(void*, E, 0xC8);
            void* pool5 = FLD(void*, E, 0x5C);
            void* res = TCALL(FnRetPtr, it, 4, 0x14)(it);
            fn_80112E94(pool5, res);

            f32 v10[2];
            v10[0] = lbl_1_rodata_160CC;
            v10[1] = lbl_1_rodata_160CC;
            FLD(void*, E, 0xCC) = fn_1_1240E4(self, v10, 3);
            it = FLD(void*, E, 0xCC);
            pool5 = FLD(void*, E, 0x5C);
            res = TCALL(FnRetPtr, it, 4, 0x14)(it);
            fn_80112E94(pool5, res);
        }
    }

    f32 v28[3];
    v28[0] = lbl_1_rodata_16018;
    v28[1] = lbl_1_rodata_16018;
    v28[2] = lbl_1_rodata_16018;
    fn_1_120830(e, v28);

    for (s32 j = 0; j < 9; j++) {
        FLD(void*, E, 0x60 + 4 * j) = 0;
        FLD(void*, E, 0x84 + 4 * j) = 0;
    }

    s32 flag = (FLD(s32, E, 0xB0) > 3 || FLD(s32, g28, 0x4C) > 2) ? 1 : 0;
    void* sel = base + (flag ? 0x2C0 : 0x138);
    void* r23 = fn_1_9F9C(base + 0x120, base + 0x184);
    void* r22 = fn_1_9F9C(base + 0x120, base + 0x728);
    f32 f31 = lbl_1_rodata_16018;

    s32 b0 = FLD(s32, E, 0xB0);
    for (s32 i = 0; i < b0 + 1; i++) {
        s32 off = i * 4;
        char name[16];
        char name2[64];
        if (i == b0) {
            fn_1_13A2DC(name, 0x10, base + 0x108, r22);
        } else {
            fn_1_13A2DC(name, 0x10, base + 0x194, r23, i + 1);
        }
        void* item1 = fn_1_11C7B0(self, name, sel);
        FLD(void*, E, 0x60 + off) = item1;
        if (i == b0) {
            fn_1_119C44(item1, (char*)a6 + 0xC0, (char*)a6 + 0xD0);
        } else {
            fn_1_119C44(item1, (char*)a6 + 0x80, (char*)a6 + 0x90);
        }
        void* pool6 = FLD(void*, E, 0x5C);
        void* it1 = FLD(void*, E, 0x60 + off);
        void* res1 = TCALL(FnRetPtr, it1, 4, 0x14)(it1);
        fn_80112E94(pool6, res1);

        if (i == b0) {
            fn_1_13A2DC(name2, 0x40, base + 0x2AC, a7 + 1);
        } else {
            fn_1_13A2DC(name2, 0x40, base + 0x19C, a7 + 1, i + 1);
        }
        s32 cv = fn_1_4B4AC(name2, 0);
        void* item2 = fn_1_11C7B0(self, (void*)(u32)cv, sel);
        FLD(void*, E, 0x84 + off) = item2;

        if (i == b0 && (a5 & 0xFF) != 0) {
            fn_1_11C764(FLD(void*, E, 0x84 + off), 0x64);
            copy_pose(FLD(void*, E, 0x84 + off), a6);
            fn_1_11C764(FLD(void*, E, 0x60 + off), 0x64);
            copy_pose(FLD(void*, E, 0x60 + off), a6);
        }
        if (i == a4) {
            fn_1_11C764(FLD(void*, E, 0x84 + off), 0x64);
            copy_pose(FLD(void*, E, 0x84 + off), a6);
        }
        void* pool7 = FLD(void*, E, 0x5C);
        void* it2 = FLD(void*, E, 0x84 + off);
        void* res2 = TCALL(FnRetPtr, it2, 4, 0x14)(it2);
        fn_80112E94(pool7, res2);
        f31 += FLD(f32, FLD(void*, it2, 0x74), 0xC);
    }

    f32 m1 = lbl_1_rodata_16018;
    f32 m2 = m1;
    if (b0 >= 0) {
        for (s32 j = 0; j < b0 + 1; j++) {
            f32 t0 = FLD(f32, FLD(void*, E, 0x84 + 4 * j), 0x70);
            if (t0 > m1) {
                m1 = t0;
            }
            f32 t1 = FLD(f32, FLD(void*, E, 0x60 + 4 * j), 0x70);
            if (t1 > m2) {
                m2 = t1;
            }
        }
    }
    FLD(f32, E, 0xC0) = lbl_1_rodata_160E4 + (m1 + m2);

    if (FLD(s32, g28, 0x180) == 1) {
        void* r = fn_1_9F9C(base + 0x120, base + 0x16C);
        FLD(void*, E, 0xA8) = fn_1_11C7B0(self, r, base + 0x138);
        void* it = FLD(void*, E, 0xA8);
        fn_1_119C44(it, (char*)a6 + 0xC0, (char*)a6 + 0xD0);
        void* pool8 = FLD(void*, E, 0x5C);
        void* res8 = TCALL(FnRetPtr, it, 4, 0x14)(it);
        fn_80112E94(pool8, res8);

        void* pz = FLD(void*, it, 0x74);
        f32 pc = FLD(f32, pz, 0xC);
        f31 += lbl_1_rodata_160B0 + pc;
        TCALL(FnObjPtr, E, 4, 0xC)(E, (char*)a6 + 0x46C);

        f32 vv[3];
        vv[0] = lbl_1_rodata_16008 * (lbl_1_rodata_16040 - FLD(f32, E, 0xC0));
        vv[1] = FLD(f32, a6, 0x484);
        vv[2] = FLD(f32, a6, 0x488);
        TCALL(FnMix, E, 4, 0x1C)(E, FLD(void*, a6, 0x478), vv, lbl_1_rodata_160E8);
    } else if (FLD(s32, g28, 0x180) == 0 && FLD(s32, g28, 0x184) == 2) {
        f32 v50[3];
        v50[0] = lbl_1_rodata_16034;
        v50[1] = FLD(f32, a6, 0x78);
        v50[2] = FLD(f32, a6, 0x7C);
        TCALL(FnObjPtr, E, 4, 0xC)(E, v50);
        TCALL(FnMix, E, 4, 0x1C)(E, FLD(void*, a6, 0x50), (char*)a6 + 0x74, FLD(f32, a6, 0x4C));
    } else {
        f32 v44[3];
        v44[0] = lbl_1_rodata_16034;
        v44[1] = FLD(f32, a6, 0x78);
        v44[2] = FLD(f32, a6, 0x7C);
        TCALL(FnObjPtr, E, 4, 0xC)(E, v44);

        f32 v38[3];
        v38[0] = lbl_1_rodata_16008 * (lbl_1_rodata_16040 - FLD(f32, E, 0xC0));
        v38[1] = FLD(f32, a6, 0x78);
        v38[2] = FLD(f32, a6, 0x7C);
        TCALL(FnMix, E, 4, 0x1C)(E, FLD(void*, a6, 0x50), v38, FLD(f32, a6, 0x4C));
    }

    FLD(f32, E, 0xC4) = lbl_1_rodata_160B4 + f31;
    f32 vq[2];
    vq[0] = FLD(f32, E, 0xC0);
    vq[1] = FLD(f32, E, 0xC4);
    fn_1_123B14(e, vq);
    return e;
}

extern "C" void* fn_1_123238(void* self, s32 a4, s32 a5, void* a6, s32 a7, void* a8) {
    void* entry = VCALL(FnAlloc, self, 0x1C)(self, 0xD0);
    if (entry != 0) {
        entry = fn_1_1232BC(entry, self, a4, a5, a6, a7, a8);
    }
    return entry;
}

extern "C" void fn_1_123B14(void* self, f32* v) {
    char* e = (char*)self;
    f32 c = lbl_1_rodata_160C4;
    f32 s10[2];
    s10[0] = c;
    s10[1] = v[1];

    char* o = (char*)FLD(void*, e, 0x4C);
    FLD(f32, o, 0x40) = s10[0];
    FLD(f32, o, 0x44) = s10[1];
    fn_8014E7E4(FLD(void*, o, 0x28), s10);
    step_pose(o);

    o = (char*)FLD(void*, e, 0x50);
    FLD(f32, o, 0x40) = s10[0];
    FLD(f32, o, 0x44) = s10[1];
    fn_8014E7E4(FLD(void*, o, 0x28), s10);
    step_pose(o);

    f32 s8[2];
    s8[0] = v[0];
    s8[1] = c;
    o = (char*)FLD(void*, e, 0x54);
    FLD(f32, o, 0x40) = s8[0];
    FLD(f32, o, 0x44) = s8[1];
    fn_8014E7E4(FLD(void*, o, 0x28), s8);
    step_pose(o);

    o = (char*)FLD(void*, e, 0x58);
    FLD(f32, o, 0x40) = s8[0];
    FLD(f32, o, 0x44) = s8[1];
    fn_8014E7E4(FLD(void*, o, 0x28), s8);
    step_pose(o);

    FLD(f32, e, 0x40) = v[0];
    FLD(f32, e, 0x44) = v[1];
    fn_8014E7E4(FLD(void*, e, 0x28), v);
    step_pose(e);
}

extern "C" void fn_1_123D80(void* self, f32* v) {
    char* e = (char*)self;
    fn_1_11F828(e, v);
    f32 A[3];   // sp+0x38 block
    f32 B[3];   // sp+0x2C block
    A[0] = v[0];
    A[1] = v[1];
    A[2] = v[2];
    B[0] = v[0];
    B[1] = v[1];
    B[2] = v[2];

    void* a8 = FLD(void*, e, 0xA8);
    if (a8 != 0) {
        f32 t = v[1] + (lbl_1_rodata_160AC + FLD(f32, FLD(void*, a8, 0x74), 0xC));
        B[1] = t;
        A[1] = t;
    }
    A[1] = A[1] + lbl_1_rodata_160AC;
    B[1] = B[1] + lbl_1_rodata_160AC;

    s32 b0 = FLD(s32, e, 0xB0);
    void* itB = FLD(void*, e, 0x60 + 4 * b0);
    f32 itBz = FLD(f32, itB, 0x70);
    B[0] = v[0] + (lbl_1_rodata_160EC + itBz);
    f32 f31 = itBz - FLD(f32, FLD(void*, e, 0x60), 0x70);
    if (!(f31 >= lbl_1_rodata_16018)) {
        f31 = lbl_1_rodata_16018;
    }
    A[0] = v[0] + (lbl_1_rodata_160AC + f31);

    for (s32 i = 0; i < 9; i++) {
        if (i == b0) {
            A[0] = A[0] - f31;
        }
        void* it1 = FLD(void*, e, 0x60 + 4 * i);
        if (it1 != 0) {
            TCALL(FnObjPtr, it1, 4, 0xC)(it1, A);
            A[1] = A[1] + (lbl_1_rodata_160F0 + FLD(f32, FLD(void*, it1, 0x74), 0xC));
        }
        void* it2 = FLD(void*, e, 0x84 + 4 * i);
        if (it2 != 0) {
            TCALL(FnObjPtr, it2, 4, 0xC)(it2, B);
            B[1] = B[1] + (lbl_1_rodata_160F0 + FLD(f32, FLD(void*, it2, 0x74), 0xC));
        }
    }

    if (a8 != 0) {
        f32 sp20[3];
        void* a6 = FLD(void*, e, 0xAC);
        sp20[0] = v[0] + FLD(f32, a6, 0x460);
        sp20[1] = v[1] + FLD(f32, a6, 0x464);
        sp20[2] = v[2] + FLD(f32, a6, 0x468);
        TCALL(FnObjPtr, a8, 4, 0xC)(a8, sp20);
    }

    void* c8 = FLD(void*, e, 0xC8);
    if (c8 != 0) {
        f32 sp14[3];
        sp14[0] = lbl_1_rodata_16008 * FLD(f32, e, 0xC0) + v[0];
        sp14[1] = v[1] + lbl_1_rodata_16054;
        sp14[2] = v[2];
        TCALL(FnObjPtr, c8, 4, 0xC)(c8, sp14);
    }

    void* cc = FLD(void*, e, 0xCC);
    if (cc != 0) {
        f32 sp8[3];
        sp8[0] = lbl_1_rodata_16008 * FLD(f32, e, 0xC0) + v[0];
        sp8[1] = v[1] + (FLD(f32, e, 0xC4) - lbl_1_rodata_16054);
        sp8[2] = v[2];
        TCALL(FnObjPtr, cc, 4, 0xC)(cc, sp8);
    }
}

extern "C" void fn_1_124084(void* self, f32* v) {
    fn_800A6EE0((char*)FLD(void*, self, 0x48) + 0x20, v);
    FLD(f32, self, 0x30) = v[0];
    FLD(f32, self, 0x34) = v[1];
    FLD(f32, self, 0x38) = v[2];
}
