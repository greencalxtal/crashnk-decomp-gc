// REL unit .text 0xFB8B4..0xFC120 (hot census function, HUD): per-frame HUD
// counter/element animation update (the race position/speed panel that
// interpolates its origin and offset vectors toward a target and formats the
// value string), plus the element destructor that follows it.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_FB8B4: same calls, vtable slots, field offsets and float updates;
//   mwcc schedules the many vector temporaries differently.
// - fn_1_FC08C: same vtable installs and conditional delete helper.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0fb228.s), not from
// the m2c draft: m2c invents float arguments from leftover registers.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VTP(p) (*(void***)((u8*)(p) + 4))

// engine globals (pointer variables unless noted)
extern "C" void* lbl_1_bss_12C5C;
extern "C" void* lbl_1_bss_84C0;
extern "C" f32 lbl_80239B10[3];
extern "C" char lbl_1_data_14D84[];
extern "C" u8 lbl_1_data_14D88[];
extern "C" u8 lbl_1_data_13500[];
extern "C" f32 lbl_1_rodata_15C98;
extern "C" f32 lbl_1_rodata_15C9C;
extern "C" f32 lbl_1_rodata_15CA0;
extern "C" f32 lbl_1_rodata_15CA4;

extern "C" void* fn_1_4EDD8(void*, void*);
extern "C" void fn_1_13A2DC(char*, s32, const char*, ...);
extern "C" void fn_1_EDD8C(void*, void*);
extern "C" void fn_1_ED1D4(void*, void*);
extern "C" void fn_1_ED0E8(void*, void*);
extern "C" f32 fn_80147CD8(void*, void*);
extern "C" void fn_80006E00(void*);

typedef void (*VFn)(void*, s32);
typedef f32 (*VFnF)(void*);

static s32 frame_delta() {
    void* p = lbl_1_bss_84C0;
    p = *(void**)((u8*)p + 4);
    return *(s32*)((u8*)p + 8);
}

static void set_vec3(void* obj, f32 x, f32 y, f32 z) {
    f32 v[3];
    v[0] = x;
    v[1] = y;
    v[2] = z;
    fn_1_ED0E8(obj, v);
}

// {x + ret, y + k, z + k, x} at the call's vector address
static void set_vec4(void* obj, f32 x, f32 y, f32 z, f32 ret, f32 k) {
    f32 v[4];
    v[0] = x + ret;
    v[1] = y + k;
    v[2] = z + k;
    v[3] = x;
    fn_1_ED0E8(obj, v);
}

extern "C" void fn_1_FB8B4(void* self) {
    void* ent = fn_1_4EDD8(lbl_1_bss_12C5C, PTR(self, 0x1C));
    ((VFn)VTP(PTR(self, 0x20))[0x20 / 4])(PTR(self, 0x20), 0);
    f32 value = ((VFnF)VTP(PTR(self, 0x24))[0x20 / 4])(PTR(self, 0x24));
    s32 count = S32(ent, 0x18);
    S32(self, 0xA4) = count;
    if (count < 3) {
        U8(self, 0x6C) = 0;
        ((VFn)VTP(PTR(self, 0x20))[0x2C / 4])(PTR(self, 0x20), 0);
        ((VFn)VTP(PTR(self, 0x24))[0x2C / 4])(PTR(self, 0x24), 0);
        return;
    }
    if (U8(self, 0x6C) == 0) {
        char buf[0x50];
        fn_1_13A2DC(buf, 0x32, lbl_1_data_14D84, value);
        fn_1_EDD8C(PTR(self, 0x20), buf);
        F32(self, 0x4C) = lbl_80239B10[0];
        F32(self, 0x50) = lbl_80239B10[1];
        F32(self, 0x54) = lbl_80239B10[2];
        fn_1_ED1D4(PTR(self, 0x20), (u8*)PTR(self, 0x24) + 0x3C);
        S32(self, 0x9C) = 0;
        S32(self, 0xA0) = count;
        F32(self, 0x40) = F32(self, 0x28);
        F32(self, 0x44) = F32(self, 0x2C);
        F32(self, 0x48) = F32(self, 0x30);
        set_vec3(PTR(self, 0x20), F32(self, 0x28) + F32(self, 0x4C),
                 F32(self, 0x2C) + F32(self, 0x50),
                 F32(self, 0x30) + F32(self, 0x54));
        f32 ret = fn_80147CD8(PTR(PTR(self, 0x20), 0x8C),
                              (u8*)PTR(self, 0x20) + 0x58);
        set_vec4(PTR(self, 0x24), F32(self, 0x28) + F32(self, 0x58),
                 F32(self, 0x2C) + F32(self, 0x50),
                 F32(self, 0x30) + F32(self, 0x60), ret, lbl_1_rodata_15C98);
        S32(self, 0x98) = S32(self, 0x70);
        if (S32(self, 0x70) > 0) {
            f32 n = (f32)S32(self, 0x70);
            f32 s = lbl_1_rodata_15C9C / n;
            F32(self, 0x78) = (F32(self, 0x34) - F32(self, 0x28)) * s;
            F32(self, 0x7C) = (F32(self, 0x38) - F32(self, 0x2C)) * s;
            F32(self, 0x80) = (F32(self, 0x3C) - F32(self, 0x30)) * s;
        }
        U8(self, 0x6C) = 1;
        ((VFn)VTP(PTR(self, 0x20))[0x2C / 4])(PTR(self, 0x20), 1);
        ((VFn)VTP(PTR(self, 0x24))[0x2C / 4])(PTR(self, 0x24), 1);
        return;
    }
    s32 dt = frame_delta();
    if (S32(self, 0x98) > 0) {
        S32(self, 0x98) -= dt;
        if (S32(self, 0x98) > 0) {
            f32 f = (f32)dt;
            F32(self, 0x40) += F32(self, 0x78) * f;
            F32(self, 0x44) += F32(self, 0x7C) * f;
            F32(self, 0x48) += F32(self, 0x80) * f;
        } else {
            F32(self, 0x40) = F32(self, 0x34);
            F32(self, 0x44) = F32(self, 0x38);
            F32(self, 0x48) = F32(self, 0x3C);
        }
        set_vec3(PTR(self, 0x20), F32(self, 0x40) + F32(self, 0x4C),
                 F32(self, 0x44) + F32(self, 0x50),
                 F32(self, 0x48) + F32(self, 0x54));
        f32 ret = fn_80147CD8(PTR(PTR(self, 0x20), 0x8C),
                              (u8*)PTR(self, 0x20) + 0x58);
        set_vec4(PTR(self, 0x24), F32(self, 0x40) + F32(self, 0x58),
                 F32(self, 0x44) + F32(self, 0x5C),
                 F32(self, 0x48) + F32(self, 0x60), ret, lbl_1_rodata_15C98);
    }
    if (S32(self, 0x9C) > 0) {
        S32(self, 0x9C) -= dt;
        if (S32(self, 0x9C) > 0) {
            f32 f = (f32)dt;
            F32(self, 0x4C) += F32(self, 0x84) * f;
            F32(self, 0x50) += F32(self, 0x88) * f;
            F32(self, 0x54) += F32(self, 0x8C) * f;
            f32 n = (f32)S32(self, 0x74);
            f32 z = F32(self, 0x90) * n;
            f32 w = F32(self, 0x94) * n;
            f32 v[4];
            v[0] = z;
            v[1] = w;
            v[2] = F32(PTR(self, 0x20), 0x3C) + z;
            v[3] = F32(PTR(self, 0x20), 0x40) + w;
            fn_1_ED1D4(PTR(self, 0x20), &v[2]);
        } else {
            F32(self, 0x4C) = lbl_80239B10[0];
            F32(self, 0x50) = lbl_80239B10[1];
            F32(self, 0x54) = lbl_80239B10[2];
            fn_1_ED1D4(PTR(self, 0x20), (u8*)PTR(self, 0x24) + 0x3C);
        }
        set_vec3(PTR(self, 0x20), F32(self, 0x40) + F32(self, 0x4C),
                 F32(self, 0x44) + F32(self, 0x50),
                 F32(self, 0x48) + F32(self, 0x54));
        f32 ret = fn_80147CD8(PTR(PTR(self, 0x20), 0x8C),
                              (u8*)PTR(self, 0x20) + 0x58);
        set_vec4(PTR(self, 0x24), F32(self, 0x40) + F32(self, 0x58),
                 F32(self, 0x44) + F32(self, 0x5C),
                 F32(self, 0x48) + F32(self, 0x60), ret, lbl_1_rodata_15C98);
    }
    if (S32(self, 0xA0) != count) {
        char buf[0x50];
        fn_1_13A2DC(buf, 0x32, lbl_1_data_14D84, count);
        fn_1_EDD8C(PTR(self, 0x20), buf);
        S32(self, 0xA0) = count;
        f32 v[2];
        v[0] = F32(PTR(self, 0x24), 0x3C) + F32(self, 0x64);
        v[1] = F32(PTR(self, 0x24), 0x40) + F32(self, 0x68);
        fn_1_ED1D4(PTR(self, 0x20), v);
        void* elem = PTR(self, 0x20);
        f32 ret = fn_80147CD8(PTR(elem, 0x8C), buf);
        f32 k = lbl_1_rodata_15CA0;
        F32(self, 0x4C) = ret * (F32(PTR(self, 0x24), 0x3C) - F32(elem, 0x3C)) * k;
        F32(self, 0x50) = F32(PTR(elem, 0x8C), 0x0C) *
                          (F32(PTR(self, 0x24), 0x40) - F32(elem, 0x40)) * k;
        set_vec3(PTR(self, 0x20), F32(self, 0x40) + F32(self, 0x4C),
                 F32(self, 0x44) + F32(self, 0x50),
                 F32(self, 0x48) + F32(self, 0x54));
        fn_80147CD8(PTR(PTR(self, 0x20), 0x8C),
                    (u8*)PTR(self, 0x20) + 0x58);
        set_vec4(PTR(self, 0x24), F32(self, 0x40) + F32(self, 0x58),
                 F32(self, 0x44) + F32(self, 0x5C),
                 F32(self, 0x48) + F32(self, 0x60), ret, lbl_1_rodata_15C98);
        if (S32(self, 0x74) > 0) {
            f32 n = (f32)S32(self, 0x74);
            f32 s = lbl_1_rodata_15C9C / n;
            F32(self, 0x90) = (F32(PTR(self, 0x24), 0x3C) -
                              F32(PTR(self, 0x20), 0x3C)) * s;
            F32(self, 0x94) = (F32(PTR(self, 0x24), 0x40) -
                              F32(PTR(self, 0x20), 0x40)) * s;
            f32 s2 = lbl_1_rodata_15CA4 / n;
            F32(self, 0x84) = F32(self, 0x4C) * s2;
            F32(self, 0x88) = F32(self, 0x50) * s2;
            F32(self, 0x8C) = F32(self, 0x54) * s2;
        }
        S32(self, 0x9C) = S32(self, 0x74);
    }
}

extern "C" void* fn_1_FC08C(void* self, s16 flag) {
    if (self != 0) {
        PTR(self, 0x4) = lbl_1_data_14D88;
        ((VFn)VTP(PTR(self, 0x20))[0x24 / 4])(PTR(self, 0x20), 0);
        ((VFn)VTP(PTR(self, 0x24))[0x24 / 4])(PTR(self, 0x24), 0);
        if (self != 0) {
            PTR(self, 0x4) = lbl_1_data_13500;
        }
        if (flag > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
