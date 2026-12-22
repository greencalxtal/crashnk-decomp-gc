// REL unit .text 0xF41DC..0xF49B0 (hot census functions, HUD): the base
// screen/HUD object's destructor and per-frame visibility helpers. The object
// owns two reference-counted sub objects at +0x60..+0x70, a screen id at
// +0x80, a fade value at +0x84 (previous +0x88) and two float tables at
// +0x74/+0x78.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, vtable slots,
// field offsets and constants as retail; mwcc schedules the float chains
// differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0f41dc.s).

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S16(p, off) (*(s16*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define FL(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_28B0;
extern "C" void* lbl_1_bss_43CDC;
extern "C" u8 lbl_1_rodata_180[];
extern "C" u8 lbl_1_data_145A8[];
extern "C" u8 lbl_1_data_14668[];
extern "C" u8 lbl_1_data_14680[];
extern "C" u8 lbl_1_data_147D0[];
extern "C" f32 lbl_1_rodata_15B3C;
extern "C" f32 lbl_1_rodata_15B40;
extern "C" f32 lbl_1_rodata_15B44;
extern "C" f32 lbl_1_rodata_15B48;
extern "C" f32 lbl_1_rodata_15B4C;

extern "C" void fn_1_ED344(void* self, u8 a);
extern "C" void fn_1_EFC8C(void* self, s32 a);
extern "C" void fn_1_EFDCC(void* self, char* name, void* value);
extern "C" s32 fn_1_1031B8(void* mgr, void* name, s32 a, s32 b, s32 c, f32 f1,
                         f32 f2);
extern "C" void fn_1_103308(void* mgr, s32 id);
extern "C" void fn_80006E00(void* p);
extern "C" void fn_800590E4(void* p);
extern "C" s32 strcmp(char* a, char* b);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void* fn_1_4EDD8(void* a, s32 b);
extern "C" void* fn_1_4EDC8(void* a, s32 b);
extern "C" void fn_8012DC28(void* a, s32 b);
extern "C" void fn_8012DC94(void* a, s32 b);
extern "C" void fn_800A66FC(void* m);
extern "C" void fn_800A72A0(void* m, f32 x, f32 y, f32 z);
extern "C" void fn_800A6E80(void* m, void* v);
extern "C" void fn_800A68D8(void* m, void* b);

// Release a reference-counted object stored at self+off.
#define RELEASE_AT(self, off)                                                  \
    do {                                                                       \
        void* p_ = PTR(self, off);                                              \
        if (p_ != 0) {                                                         \
            S32(p_, 4) = S32(p_, 4) - 1;                                        \
            if ((S32(p_, 4) & 0x7FFFFF) == 0)                                   \
                fn_800590E4(p_);                                               \
        }                                                                      \
    } while (0)

// 0xF41DC: deleting destructor.
extern "C" void* fn_1_F41DC(void* self, s16 a1) {
    if (self) {
        PTR(self, 4) = lbl_1_data_147D0;
        ((void (*)(void*, void*))VFN(PTR(self, 0), 0x2C))(
            PTR(self, 0), PTR(self, 0x74));
        ((void (*)(void*, void*))VFN(PTR(self, 0), 0x2C))(
            PTR(self, 0), PTR(self, 0x78));
        if (S32(self, 0x80) != -1) {
            fn_1_103308(lbl_1_bss_43CDC, S32(self, 0x80));
            S32(self, 0x80) = -1;
        }
        RELEASE_AT(self, 0x70);
        RELEASE_AT(self, 0x6C);
        RELEASE_AT(self, 0x68);
        RELEASE_AT(self, 0x64);
        RELEASE_AT(self, 0x60);
        fn_1_EFC8C(self, 0);
        if (a1 > 0)
            fn_80006E00(self);
    }
    return self;
}

// 0xF4384: show/hide the screen id at +0x80 from the fade value and the
// on/off flag.
extern "C" void fn_1_F4384(void* self, u8 arg) {
    fn_1_ED344(self, arg);
    if (arg) {
        if (FL(self, 0x84) > lbl_1_rodata_15B3C) {
            if (FL(self, 0x84) < FL(self, 0x88)) {
                if (S32(self, 0x80) != -1) {
                    if (U8(self, 0x8C) != 0)
                        fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_14668, 0, 0,
                                    0, lbl_1_rodata_15B3C,
                                    lbl_1_rodata_15B40);
                    fn_1_103308(lbl_1_bss_43CDC, S32(self, 0x80));
                    S32(self, 0x80) = -1;
                }
            } else if (S32(self, 0x80) == -1) {
                S32(self, 0x80) =
                    fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_14680, 0, 0, 1,
                                lbl_1_rodata_15B3C, lbl_1_rodata_15B40);
            }
        }
    } else {
        if (S32(self, 0x80) != -1) {
            if (U8(self, 0x8C) != 0 &&
                FL(self, 0x84) <= lbl_1_rodata_15B3C)
                fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_14668, 0, 0, 0,
                            lbl_1_rodata_15B3C, lbl_1_rodata_15B40);
            fn_1_103308(lbl_1_bss_43CDC, S32(self, 0x80));
            S32(self, 0x80) = -1;
        }
    }
}

// 0xF450C: option callback, toggles the +0x5C flag from the option name.
extern "C" void fn_1_F450C(void* self, char* name, void* value) {
    fn_1_EFDCC(self, name, value);
    if (strcmp(name, (char*)lbl_1_data_145A8 + 0xF0) == 0) {
        if (fn_8003D81C(value, lbl_1_data_145A8 + 0xFC) == 0)
            U8(self, 0x5C) = 1;
        else if (fn_8003D81C(value, lbl_1_data_145A8 + 0x104) == 0)
            U8(self, 0x5C) = 0;
    }
}

// The widget seen through its virtuals: the vtable pointer sits at +4 and
// show(on) is slot 0x2C.
struct Widget {
    void* pool;  // 0x00
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void show(s32 on);  // 0x2C
};

// 0xF45A0: per-frame fade/screen update.
extern "C" void fn_1_F45A0(u8* self) {
    f32 f29;
    f32 f30;
    f32 f31;
    void* r31;
    void* r3;
    f32* t74;
    f32* t78;
    f32 m2[16];
    f32 v3[3];

    r31 = fn_1_4EDD8(lbl_1_bss_12C5C, S32(self, 0x1C));
    r3 = fn_1_4EDC8(lbl_1_bss_12C5C, S32(self, 0x1C));
    if (r3 == 0) {
        ((Widget*)self)->show(0);
        return;
    }
    {
        s32 state = S32(PTR(r31, 4), 0x3E0);
        s32 on = 1;
        if (!(state == 6) && state != 5)
            on = 0;
        U8(self, 0x8C) = (u8)on;
    }
    FL(self, 0x88) = FL(self, 0x84);
    FL(self, 0x84) = FL(r31, 8) / FL(r31, 0xC);
    {
        if (U8(PTR(r3, 8), 0x36) == 0 &&
            lbl_1_rodata_180[S32(lbl_1_bss_28B0, 0x24C)] != 0)
            goto L_46CC;
    }
    if (U8(self, 0x5C) == 0) {
        ((Widget*)self)->show(0);
        FL(self, 0x84) = lbl_1_rodata_15B3C;
        return;
    }
    goto L_4764;
L_46CC:
    if (FL(self, 0x84) <= lbl_1_rodata_15B3C) {
        ((Widget*)self)->show(0);
        return;
    }
    {
        s32 state = S32(PTR(r31, 4), 0x3E0);
        s32 flag = U8(self, 0x5C);
        if ((flag & (state == 6)) != 0)
            goto L_4764;
        if (((flag == 0) & (state == 5)) != 0)
            goto L_4764;
    }
    ((Widget*)self)->show(0);
    FL(self, 0x84) = lbl_1_rodata_15B3C;
    return;
L_4764:
    ((Widget*)self)->show(1);
    if (PTR(self, 0x70) != 0) {
        s32 v = 0;
        if (PTR(PTR(self, 0x70), 0x1C) != 0)
            v = S32(PTR(PTR(self, 0x70), 0x1C), 8);
        if (v == 2) {
            if (FL(self, 0x84) > lbl_1_rodata_15B44) {
                fn_8012DC28(PTR(self, 0x70), 1);
                fn_8012DC94(PTR(self, 0x70), 0);
            } else {
                fn_8012DC94(PTR(self, 0x70), 1);
                fn_8012DC28(PTR(self, 0x70), 0);
            }
        }
    }
    if (S32(self, 0x7C) < 2)
        return;
    if (FL(self, 0x84) < lbl_1_rodata_15B40) {
        s32 n = S32(self, 0x7C);
        s32 i = (s32)(FL(self, 0x84) * (f32)(n - 1));
        t74 = (f32*)PTR(self, 0x74);
        t78 = (f32*)PTR(self, 0x78);
        f32 inv = lbl_1_rodata_15B40 / (f32)(n - 1);
        f32 frac = (FL(self, 0x84) - inv * (f32)i) / inv;
        f32 keep = lbl_1_rodata_15B40 - frac;
        f32 ax = t74[i * 2];
        f32 ay = t74[i * 2 + 1];
        f32 bx = t74[(i + 1) * 2];
        f32 by = t74[(i + 1) * 2 + 1];
        f29 = t78[i];
        f31 = ax * keep + bx * frac;
        f30 = ay * keep + by * frac;
    } else {
        // n points, n - 1 segment angles: the last angle is at n - 2
        s32 n = S32(self, 0x7C);
        t78 = (f32*)PTR(self, 0x78);
        t74 = (f32*)PTR(self, 0x74);
        f29 = t78[n - 2];
        f31 = t74[(n - 1) * 2];
        f30 = t74[(n - 1) * 2 + 1];
    }
    fn_800A66FC(m2);
    v3[0] = f31;
    v3[1] = -f30;
    v3[2] = lbl_1_rodata_15B48;
    fn_800A72A0(m2, lbl_1_rodata_15B3C, lbl_1_rodata_15B3C,
                lbl_1_rodata_15B4C * f29);
    if (PTR(self, 0x64) != 0) {
        void* p = (u8*)PTR(self, 0x64) + 0x20;
        fn_800A6E80(p, v3);
        fn_800A68D8(p, m2);
    }
    if (PTR(self, 0x6C) != 0) {
        void* p = (u8*)PTR(self, 0x6C) + 0x20;
        fn_800A6E80(p, v3);
        fn_800A68D8(p, m2);
    }
}
