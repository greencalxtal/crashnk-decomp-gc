// REL unit .text 0x530B8..0x53774 (hot census functions, front end): the
// constructor of the menu-screen object and its two destructors. The object
// is 0x130+ bytes: vtable pointers at +4/+0x30, a scene child at +0x30, the
// option list and its message table at +0x78/+0x7C, two sub objects at
// +0x80/+0x88, the menu at +0x28 and a 0x20-byte scratch buffer at +0xEC.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, vtable slots,
// field offsets and constants as retail; mwcc orders the long initialiser
// store sequence differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0530b8.s).

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S16(p, off) (*(s16*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" u8 lbl_1_data_B2AC[];
extern "C" u8 lbl_1_data_B2F0[];
extern "C" f32 lbl_1_rodata_14618[];
extern "C" f32 lbl_1_rodata_1461C[];
extern "C" f32 lbl_1_rodata_14620[];
extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_950;
extern "C" void* lbl_1_bss_967C;

extern "C" void fn_1_169C94(void* self, void* a1, void* a2, void* vec, f32 f1,
                            f32 f2);
extern "C" void fn_1_169CFC(void* self, s32 a1);
extern "C" void fn_1_AE7C0(void* obj);
extern "C" void fn_1_AE80C(void* obj, s32 a1);
extern "C" void* fn_1_AE9D4(void* a, void* b, void* c);
extern "C" void fn_1_AE9F4(void* obj, s32 a1);
extern "C" void* fn_1_8AEF4(void* a, u8 b, s32 c, s32 d);
extern "C" void fn_1_8AF68(void* obj);
extern "C" void* fn_1_9FF2C(void* a, void* vec, void* c);
extern "C" void fn_1_9FF98(void* obj);
extern "C" void* fn_1_C07A0(void* a, void* b, void* c);
extern "C" void fn_1_C07C8(void* obj, s32 a1);
extern "C" void fn_80006E00(void* obj);
extern "C" void* memset(void* dst, s32 val, u32 n);
extern "C" void fn_1_2D79C(void* out, void* obj, s32 a, s32 b);
extern "C" void fn_1_2B4A0(void* out, void* in);

// 0x530B8: constructor.
extern "C" void* fn_1_530B8(void* self, void* a1, void* a2, void* a3, void* a4,
                           f32* vec, void* a6, u32 a7, void* a8, void* a9,
                           void* a10) {
    f32 v3[3];
    f32 f0 = lbl_1_rodata_14620[0];

    v3[0] = vec[0];
    v3[1] = vec[1];
    v3[2] = vec[2];
    fn_1_169C94(self, a1, a2, v3, lbl_1_rodata_14618[0],
                lbl_1_rodata_1461C[0]);
    fn_1_AE7C0((u8*)self + 0x30);
    PTR(self, 4) = lbl_1_data_B2F0;
    PTR(self, 0x30) = lbl_1_data_B2F0 + 0x10;
    PTR(self, 0x38) = (void*)a7;
    PTR(self, 4) = lbl_1_data_B2AC;
    PTR(self, 0x30) = lbl_1_data_B2AC + 0x10;
    F32(self, 0x6C) = f0;
    F32(self, 0x68) = f0;
    F32(self, 0x64) = f0;
    F32(self, 0x60) = f0;
    F32(self, 0x5C) = f0;
    U8(self, 0x74) = 0;
    U8(self, 0x73) = 0;
    U8(self, 0x72) = 0;
    U8(self, 0x71) = 0;
    U8(self, 0x70) = 0;
    U8(self, 0x77) = 0;
    U8(self, 0x76) = 0;
    U8(self, 0x75) = 0;
    PTR(self, 0x7C) = 0;
    U8(self, 0x84) = 0;
    PTR(self, 0x88) = 0;
    PTR(self, 0x8C) = 0;
    PTR(self, 0x90) = 0;
    PTR(self, 0x94) = 0;
    PTR(self, 0x98) = 0;
    PTR(self, 0x9C) = 0;
    PTR(self, 0xA0) = 0;
    PTR(self, 0xA4) = 0;
    PTR(self, 0xA8) = 0;
    U8(self, 0xAC) = 0;
    PTR(self, 0xB0) = 0;
    S32(self, 0xB4) = -1;
    F32(self, 0xB8) = f0;
    U8(self, 0xBC) = 0;
    PTR(self, 0xC0) = 0;
    F32(self, 0xC4) = f0;
    U8(self, 0xC8) = 0;
    PTR(self, 0xCC) = 0;
    PTR(self, 0xD0) = 0;
    PTR(self, 0xD4) = a3;
    PTR(self, 0xD8) = a3;
    PTR(self, 0xDC) = a4;
    PTR(self, 0x130) = 0;
    PTR(self, 0x134) = 0;
    U8(self, 0x138) = 0;
    U8(self, 0x139) = 0;
    U8(self, 0x13A) = 0;
    U8(self, 0x13B) = 0;
    PTR(self, 0x140) = 0;
    U8(self, 0x144) = 0;
    U8(self, 0x150) = 0;
    U8(self, 0x151) = 0;
    PTR(self, 0x154) = 0;
    PTR(self, 0x158) = 0;
    U8(self, 0x15C) = 0;
    PTR(self, 0x160) = 0;
    PTR(self, 0x164) = 0;
    F32(self, 0x168) = f0;
    U8(self, 0x16C) = 0;
    U8(self, 0x16D) = 0;
    {
        void* o = (u8*)lbl_1_bss_730 + 0x98;
        S32(self, 0xC0) = ((s32 (*)(void*))VFN(o, 0x14))(o);
    }
    if (a8 == 0) {
        void* l;
        PTR(self, 0x78) = fn_1_8AEF4(PTR(self, 0), (u8)a2, (a7 >> 2) & 1, 1);
        l = PTR(self, 0x78);
        PTR(l, 0x38) = self;
        PTR(l, 0x3C) = 0;
        ((void (*)(void*, void*, void*, void*))VFN(self, 0x28))(
            self, vec, a6, PTR(self, 0x78));
    } else {
        PTR(self, 0x78) = a8;
        PTR(a8, 0x38) = self;
        PTR(a8, 0x3C) = 0;
    }
    if (a9 != 0) {
        PTR(self, 0x7C) = a9;
        PTR(a9, 4) = self;
    } else {
        f32 v2[3];
        v2[0] = vec[0];
        v2[1] = vec[1];
        v2[2] = vec[2];
        PTR(self, 0x7C) = fn_1_9FF2C(PTR(self, 0), v2, self);
    }
    {
        void* m = PTR(self, 0);
        void* r = ((void* (*)(void*, s32))VFN(m, 0x1C))(m, 0x18);
        if (r != 0)
            r = fn_1_AE9D4(r, m, self);
        PTR(self, 0x80) = r;
    }
    if (a10 != 0) {
        PTR(self, 0x88) = a10;
        PTR(a10, 4) = self;
    } else {
        void* m = PTR(self, 0);
        void* r = ((void* (*)(void*, s32))VFN(m, 0x1C))(m, 0x8C);
        if (r != 0)
            r = fn_1_C07A0(r, m, self);
        PTR(self, 0x88) = r;
    }
    if (U8(lbl_1_bss_950, 0x369) != 0) {
        void* m = PTR(self, 0);
        void* r = ((void* (*)(void*, s32))VFN(m, 0x1C))(m, 0x14);
        if (r != 0) {
            PTR(r, 0) = m;
            S32(r, 8) = 0x200;
            PTR(r, 4) = ((void* (*)(void*, s32))VFN(m, 0x1C))(m, 0x40);
            {
                s32 size = S32(r, 8);
                if (size & 7)
                    size += 8 - (size & 7);
                memset(PTR(r, 4), 0, (u32)size >> 3);
            }
            S32(r, 0xC) = 0;
            S32(r, 0x10) = 0;
        }
        PTR(self, 0x28) = r;
    }
    S32(self, 0xE0) = 0;
    S32(self, 0xE4) = 0;
    S32(self, 0xE8) = 0;
    memset((u8*)self + 0xEC, 0, 0x20);
    memset((u8*)self + 0x10C, 0, 0x20);
    S32(self, 0x12C) = 0;
    return self;
}

// 0x534A8: destructor.
extern "C" void* fn_1_534A8(void* self, s16 a1) {
    if (self) {
        PTR(self, 4) = lbl_1_data_B2F0;
        PTR(self, 0x30) = lbl_1_data_B2F0 + 0x10;
        fn_1_AE80C((u8*)self + 0x30, 0);
        fn_1_169CFC(self, 0);
        if (a1 > 0)
            fn_80006E00(self);
    }
    return self;
}

// 0x53520: deleting destructor.
extern "C" void* fn_1_53520(void* self, s16 a1) {
    if (self) {
        PTR(self, 4) = lbl_1_data_B2AC;
        PTR(self, 0x30) = lbl_1_data_B2AC + 0x10;
        {
            struct {
                void* a;
                void* b;
                u32 c;
                u8 d;
            } it;
            void* p20;
            void* p24;
            u32 key;
            u32 tag;
            u32 guard;
            fn_1_2D79C(&it, lbl_1_bss_967C, 8, 0xFF);
            p20 = it.a;
            p24 = it.b;
            key = it.c;
            tag = it.d;
            guard = key + 0x10000;
            for (;;) {
                void* x;
                fn_1_2B4A0(&x, p20);
                if (x == p24)
                    break;
                {
                    void* obj = PTR(p24, 8);
                    if (S32(obj, 0x40) == (s32)self)
                        S32(obj, 0x40) = 0;
                }
                p24 = PTR(p24, 0);
                for (;;) {
                    void* y;
                    void* obj;
                    fn_1_2B4A0(&y, p20);
                    if (y == p24)
                        break;
                    obj = PTR(p24, 8);
                    if (guard == 0xFFFF)
                        break;
                    if (key & S32(obj, 0x38))
                        break;
                    if (tag == U8(obj, 8))
                        break;
                    p24 = PTR(p24, 0);
                }
            }
        }
        if (U8(lbl_1_bss_950, 0x369) != 0) {
            void* p = PTR(self, 0x28);
            if (p != 0)
                ((void (*)(void*, void*))VFN(PTR(p, 0), 0x2C))(PTR(p, 0),
                                                              PTR(p, 4));
            ((void (*)(void*, void*))VFN(PTR(p, 0), 0x2C))(PTR(p, 0), p);
        }
        if (PTR(self, 0x7C) != 0) {
            fn_1_9FF98(PTR(self, 0x7C));
            PTR(self, 0x7C) = 0;
        }
        if (PTR(self, 0x78) != 0)
            fn_1_8AF68(PTR(self, 0x78));
        {
            void* p = PTR(self, 0x80);
            fn_1_AE9F4(p, -1);
            ((void (*)(void*, void*))VFN(PTR(p, 0), 0x2C))(PTR(p, 0), p);
        }
        {
            void* p = PTR(self, 0x88);
            if (p != 0) {
                fn_1_C07C8(p, -1);
                ((void (*)(void*, void*))VFN(PTR(p, 0), 0x2C))(PTR(p, 0), p);
            }
        }
        if (self) {
            PTR(self, 4) = lbl_1_data_B2F0;
            PTR(self, 0x30) = lbl_1_data_B2F0 + 0x10;
            fn_1_AE80C((u8*)self + 0x30, 0);
            fn_1_169CFC(self, 0);
        }
        if (a1 > 0)
            fn_80006E00(self);
    }
    return self;
}
