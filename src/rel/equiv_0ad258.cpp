// REL unit .text 0xAD258..0xADDB8 (hot census function, game modes and scene
// dispatch): per-frame update of the race intro/results overlay. It sets up
// the two TEV colour registers from self+0xC/self+0x10, fetches the scene
// object through self+4 (vtable 0x8C), builds a fade object with
// fn_800DE390, feeds it four fade vectors (vtable 0x68/0x9C) and a transform,
// saves and clears a dozen scene-object settings (vtable 0x120..0x3B8),
// installs the fade object and a HUD panel, then fills five HUD slots
// (fn_800DE390 + vtable 0x54 with a width from fn_80147C6C, fn_1_1E4830, a
// transform from fn_800A6EE0 and more vtable 0x31C/0x1EC/0xF8/0xE0/0x10C
// calls), restores every saved setting and releases the references.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_AD258: same calls, vtable slots, field offsets and float updates as
//   retail; mwcc schedules the long straight-line setup and the reference
//   releases differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0ad258.s).

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U16(p, off) (*(u16*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" void* lbl_1_bss_4604;
extern "C" char lbl_1_data_10A9C[];
extern "C" char lbl_802399F0[];
extern "C" f32 lbl_1_rodata_15030;
extern "C" f32 lbl_1_rodata_15034;

extern "C" void GXSetDispCopySrc(s32, s32, u16, u16);
extern "C" void GXSetDispCopyDst(u16, u16);
extern "C" void* fn_800DE390(s32);
extern "C" void fn_800A66FC(void*);
extern "C" void fn_800A786C(void*, f32, f32, f32, f32, f32, f32);
extern "C" void fn_800A6EE0(void*, void*);
extern "C" s32 fn_80147C6C(void*, void*, u32);
extern "C" void* fn_8009768C(void*, s32);
extern "C" void fn_800590E4(void*);
extern "C" void* fn_1_F765C(void*);
extern "C" void fn_1_1E4830(void*, void*, void*, s32, s32, void*);

static void release(void* p) {
    if (p != 0) {
        s32 n = S32(p, 4) - 1;
        S32(p, 4) = n;
        if ((n & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

extern "C" void fn_1_AD258(void* self) {
    if (F32(self, 0x1C) < lbl_1_rodata_15030) {
        void* scene;
        void* fade;
        void* bane;
        void* slots[5];
        u32 flags = 0;
        f32 height;
        f32 width;
        u8 sF2, sF1, sF0;
        s32 s25, s24, s23, s22, s21, s20, s19, s18;
        float v[4];
        float m[16];
        s32 i;

        GXSetDispCopySrc(0, 0, (u16)S32(self, 0xC), (u16)S32(self, 0x10));
        GXSetDispCopyDst((u16)S32(self, 0xC), (u16)S32(self, 0x10));
        scene = (void*)((void* (*)(void*))VFN(PTR(self, 4), 0x8C))(PTR(self, 4));

        height = (f32)S32(lbl_1_bss_4604, 0x38);
        width = (f32)S32(lbl_1_bss_4604, 0x34);
        flags = 0;
        flags = 1;
        fade = fn_800DE390(0);
        flags |= 4;
        ((void (*)(void*, u32*, s32, s32, void*))VFN(fade, 0x54))(
            fade, &flags, 4, 1, scene);

        v[0] = lbl_1_rodata_15034;
        v[1] = lbl_1_rodata_15034;
        v[2] = lbl_1_rodata_15034;
        ((void (*)(void*, s32, float*))VFN(fade, 0x68))(fade, 0, v);
        v[0] = lbl_1_rodata_15034;
        v[1] = lbl_1_rodata_15034;
        v[2] = lbl_1_rodata_15034;
        v[3] = 1.0f - F32(self, 0x1C);
        ((void (*)(void*, s32, float*, f32, f32))VFN(fade, 0x9C))(
            fade, 0, v, v[3], 1.0f);

        v[0] = width;
        v[1] = lbl_1_rodata_15034;
        v[2] = lbl_1_rodata_15034;
        ((void (*)(void*, s32, float*))VFN(fade, 0x68))(fade, 1, v);
        v[0] = lbl_1_rodata_15034;
        v[1] = lbl_1_rodata_15034;
        v[2] = lbl_1_rodata_15034;
        v[3] = 1.0f - F32(self, 0x1C);
        ((void (*)(void*, s32, float*, f32, f32))VFN(fade, 0x9C))(
            fade, 1, v, v[3], 1.0f);

        v[0] = lbl_1_rodata_15034;
        v[1] = height;
        v[2] = lbl_1_rodata_15034;
        ((void (*)(void*, s32, float*))VFN(fade, 0x68))(fade, 2, v);
        v[0] = lbl_1_rodata_15034;
        v[1] = lbl_1_rodata_15034;
        v[2] = lbl_1_rodata_15034;
        v[3] = 1.0f - F32(self, 0x1C);
        ((void (*)(void*, s32, float*, f32, f32))VFN(fade, 0x9C))(
            fade, 2, v, v[3], 1.0f);

        v[0] = width;
        v[1] = height;
        v[2] = lbl_1_rodata_15034;
        ((void (*)(void*, s32, float*))VFN(fade, 0x68))(fade, 3, v);
        v[0] = lbl_1_rodata_15034;
        v[1] = lbl_1_rodata_15034;
        v[2] = lbl_1_rodata_15034;
        v[3] = 1.0f - F32(self, 0x1C);
        ((void (*)(void*, s32, float*, f32, f32))VFN(fade, 0x9C))(
            fade, 3, v, v[3], 1.0f);

        fn_800A66FC(m);
        fn_800A786C(m, lbl_1_rodata_15034, width, height, lbl_1_rodata_15034,
                    lbl_1_rodata_15034, 1.0f);
        ((void (*)(void*, s32, void*))VFN(scene, 0x31C))(scene, 0, m);
        ((void (*)(void*, s32, void*))VFN(scene, 0x31C))(scene, 1,
                                                         lbl_802399F0);

        sF2 = (u8)((s32 (*)(void*))VFN(scene, 0x358))(scene);
        ((void (*)(void*, u32))VFN(scene, 0x354))(scene, 0);
        sF1 = (u8)((s32 (*)(void*))VFN(scene, 0x254))(scene);
        ((void (*)(void*, u32))VFN(scene, 0x250))(scene, 1);
        sF0 = (u8)((s32 (*)(void*))VFN(scene, 0x388))(scene);
        ((void (*)(void*, u32))VFN(scene, 0x384))(scene, 0);
        s25 = ((s32 (*)(void*))VFN(scene, 0x398))(scene);
        ((void (*)(void*, s32))VFN(scene, 0x394))(scene, 0);
        s24 = ((s32 (*)(void*))VFN(scene, 0x3A8))(scene);
        ((void (*)(void*, s32))VFN(scene, 0x3A4))(scene, 0);
        s23 = ((s32 (*)(void*))VFN(scene, 0x3B8))(scene);
        ((void (*)(void*, s32))VFN(scene, 0x3B4))(scene, 0);
        s22 = ((s32 (*)(void*))VFN(scene, 0x120))(scene);
        ((void (*)(void*, s32))VFN(scene, 0x11C))(scene, 0);
        s21 = ((s32 (*)(void*, s32))VFN(scene, 0x338))(scene, 0);
        ((void (*)(void*, s32, s32))VFN(scene, 0x334))(scene, 0, 0);
        s20 = ((s32 (*)(void*, s32))VFN(scene, 0x1C8))(scene, 0);
        ((void (*)(void*, s32, s32))VFN(scene, 0x1C4))(scene, 0, 0);
        s19 = ((s32 (*)(void*, s32))VFN(scene, 0x338))(scene, 1);
        ((void (*)(void*, s32, s32))VFN(scene, 0x334))(scene, 1, 0);
        s18 = ((s32 (*)(void*, s32))VFN(scene, 0x1C8))(scene, 1);
        ((void (*)(void*, s32, s32))VFN(scene, 0x1C4))(scene, 1, 0);
        ((void (*)(void*, s32, s32))VFN(scene, 0x240))(scene, 0, 1);
        ((void (*)(void*, s32))VFN(scene, 0xE4))(scene, 0);
        ((void (*)(void*, s32))VFN(scene, 0xF0))(scene, 0);
        ((void (*)(void*, void*))VFN(scene, 0xE0))(scene, 0);
        ((void (*)(void*, void*))VFN(scene, 0xE0))(scene, fade);
        ((void (*)(void*, s32, u32, s32))VFN(scene, 0x10C))(scene, 4, 2, 0);

        bane = fn_1_F765C(lbl_1_data_10A9C);
        S32(bane, 0x2C) = 2;
        if (S32(PTR(PTR(bane, 0x20), 0xC), 0x24) < 0) {
            void* info = fn_8009768C(PTR(PTR(bane, 0x20), 0xC), 0);
            s32 id = ((s32 (*)(void*, s32, s32, s32, s32, s32))VFN(
                scene, 0x1D0))(scene, S32(info, 8), S32(info, 0xC),
                               S32(info, 0x2C), 0, 0);
            ((void (*)(void*, s32, void*))VFN(scene, 0x200))(scene, id, info);
            S32(PTR(PTR(bane, 0x20), 0xC), 0x24) = id;
        }

        slots[0] = 0;
        slots[1] = 0;
        slots[2] = 0;
        slots[3] = 0;
        slots[4] = 0;
        for (i = 0; i < 5; i++) {
            u8* p = (u8*)self + 0x21 + i * 0x40;
            u32 masked;

            release(slots[i]);
            slots[i] = fn_800DE390(0);
            flags |= 4;
            masked = flags & 0xFFF0FFFF;
            flags = masked;
            flags = masked | 0x10000;
            ((void (*)(void*, u32*, s32, s32, void*))VFN(slots[i], 0x54))(
                slots[i], &flags, fn_80147C6C(bane, p, masked) * 3, 1, scene);
            fn_1_1E4830(bane, slots[i], p, -1, -1, lbl_802399F0);
            fn_800A66FC(m);
            v[0] = (f32)(S32(self, 0xC) / 2);
            v[1] = (f32)(i * 0x14 + 0xBE);
            v[2] = lbl_1_rodata_15034;
            fn_800A6EE0(m, v);
            ((void (*)(void*, s32, void*))VFN(scene, 0x31C))(scene, 1, m);
            ((void (*)(void*, s32, s32))VFN(scene, 0x1C4))(scene, 0, 1);
            ((void (*)(void*, s32, s32))VFN(scene, 0x1EC))(
                scene, S32(PTR(PTR(bane, 0x20), 0xC), 0x24), 0);
            ((void (*)(void*, s32))VFN(scene, 0xF8))(scene, -1);
            ((void (*)(void*, void*))VFN(scene, 0xE0))(scene, slots[i]);
            ((void (*)(void*, s32, u32, s32))VFN(scene, 0x10C))(
                scene, 3, (u32)S32(slots[i], 0xC) / 3, 0);
        }

        ((void (*)(void*, u32))VFN(scene, 0x354))(scene, sF2);
        ((void (*)(void*, u32))VFN(scene, 0x250))(scene, sF1);
        ((void (*)(void*, u32))VFN(scene, 0x384))(scene, sF0);
        ((void (*)(void*, s32))VFN(scene, 0x394))(scene, s25);
        ((void (*)(void*, s32))VFN(scene, 0x3A4))(scene, s24);
        ((void (*)(void*, s32))VFN(scene, 0x3B4))(scene, s23);
        ((void (*)(void*, s32))VFN(scene, 0x11C))(scene, s22);
        ((void (*)(void*, s32, s32))VFN(scene, 0x334))(scene, 0, s21);
        ((void (*)(void*, s32, s32))VFN(scene, 0x1C4))(scene, 0, s20);
        ((void (*)(void*, s32, s32))VFN(scene, 0x334))(scene, 1, s19);
        ((void (*)(void*, s32, s32))VFN(scene, 0x1C4))(scene, 1, s18);
        ((void (*)(void*, void*))VFN(scene, 0xE0))(scene, 0);

        release(slots[4]);
        release(slots[3]);
        release(slots[2]);
        release(slots[1]);
        release(slots[0]);
        release(fade);
    }
}
