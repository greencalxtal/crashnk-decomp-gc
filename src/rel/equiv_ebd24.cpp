// REL unit .text 0xEBD24..0xEC244 (hot census function, HUD): per-frame HUD
// state machine for one HUD element (a speed/timer panel that swaps its
// displayed page every 0x5DC ms and counts active players).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md):
// - fn_1_EBD24: same calls, vtable slots, field offsets and page table; mwcc
//   colours the many temporaries and lays the state switch out differently.
//
// Every call argument count and every field offset below was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0ea9ac.s), not from
// the m2c draft: m2c invents float arguments from leftover registers.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))

// engine globals (pointer variables unless noted)
extern "C" void* lbl_1_bss_16CB0;
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_7178;
extern "C" void* lbl_1_bss_1ED2C;
extern "C" u8 lbl_1_data_13528[];
extern "C" u8 lbl_1_rodata_15A00[];
extern "C" const f32 lbl_1_rodata_159C8;
extern "C" const f32 lbl_1_rodata_159CC;
extern "C" const f32 lbl_1_rodata_159D4;
extern "C" const f32 lbl_1_rodata_159E0;
extern "C" const f32 lbl_1_rodata_15A0C;
extern "C" const f32 lbl_1_rodata_15A14;
extern "C" const f32 lbl_1_rodata_15A10;

extern "C" void* fn_1_68E30(void*, void*, s32);
extern "C" void fn_800AAE38(void*, f32, f32, f32);
extern "C" void fn_1_6C3A8(void*, void*);
extern "C" s32 fn_8003D81C(void*, void*);
extern "C" void fn_1_6C160(void*, s32, s32);
extern "C" void fn_80112E94(void*, void*);
extern "C" f32 fn_1_6C0D8(void*);
extern "C" void fn_8011318C(void*, void*);
extern "C" void fn_1_69010(void*, void*);
extern "C" void* fn_1_20900(void*, s32);
extern "C" s32 fn_1_6C2FC(void*, void*);
extern "C" void fn_1_6C054(void*, void*, s32, s32, f32);
extern "C" void fn_1_ED1D4(void*, void*);
extern "C" void fn_1_EB95C(void*);
extern "C" u8 fn_1_EC524(void*, s32, s32);
extern "C" s32 fn_1_7FF50(void*, s32);
extern "C" void fn_1_EDD8C(void*, void*);
extern "C" void fn_1_ED0E8(void*, void*, f32, f32);
extern "C" void fn_1_EB5AC(void*);
extern "C" void fn_1_EB194(void*);
extern "C" int sprintf(char*, const char*, ...);

// fn_1_20900 result: vtable at +0, slot 0x34 returning a 32-bit value.
typedef s32 (*VFn32)(void*, s32);

static void hud_create(void* self) {
    void* obj = fn_1_68E30(lbl_1_bss_16CB0, (u8*)self + 0x64, 1);
    PTR(self, 0x60) = obj;
    U8(PTR(PTR(self, 0x60), 0), 0x108) = 1;
    U8(PTR(PTR(self, 0x60), 0), 0x60) = 0;
    u8 sp[0x10];
    fn_800AAE38(sp, lbl_1_rodata_159C8, lbl_1_rodata_159CC,
                lbl_1_rodata_159CC);
    fn_1_6C3A8(PTR(self, 0x60), sp);
    if (fn_8003D81C((u8*)self + 0x64, lbl_1_data_13528 + 0xC8) == 0) {
        fn_1_6C160(PTR(self, 0x60), 1, 0);
    }
    fn_80112E94(PTR(self, 0x5C), PTR(PTR(self, 0x60), 0));
}

extern "C" void fn_1_EBD24(void* self) {
    if (PTR(self, 0x60) == 0) {
        hud_create(self);
    }
    (void)fn_1_6C0D8(PTR(self, 0x60));

    if (PTR(self, 0x60) != 0) {
        s32 timer = U32(PTR(lbl_1_bss_84C0, 4), 8);
        s32 left = U32(self, 0x14C) - timer;
        U32(self, 0x14C) = left;
        if (left <= 0) {
            U32(self, 0x14C) = 0x5DC;
            u8* target = 0;
            switch (U32(self, 0xE8)) {
            case 2:  target = lbl_1_data_13528 + 0x22C; U32(self, 0xE8) = 3; break;
            case 3:  target = lbl_1_data_13528 + 0x248; U32(self, 0xE8) = 4; break;
            case 4:  target = lbl_1_data_13528 + 0x268; U32(self, 0xE8) = 2; break;
            case 6:  target = lbl_1_data_13528 + 0x288; U32(self, 0xE8) = 5; break;
            case 5:  target = lbl_1_data_13528 + 0x2A4; U32(self, 0xE8) = 7; break;
            case 7:  target = lbl_1_data_13528 + 0x2C0; U32(self, 0xE8) = 8; break;
            case 8:  target = lbl_1_data_13528 + 0x2E0; U32(self, 0xE8) = 6; break;
            case 10: target = lbl_1_data_13528 + 0x2FC; U32(self, 0xE8) = 9; break;
            case 9:  target = lbl_1_data_13528 + 0x314; U32(self, 0xE8) = 0xB; break;
            case 11: target = lbl_1_data_13528 + 0x32C; U32(self, 0xE8) = 0xC; break;
            case 12: target = lbl_1_data_13528 + 0x348; U32(self, 0xE8) = 0xA; break;
            }
            if (target != 0) {
                fn_8011318C(PTR(self, 0x5C), PTR(PTR(self, 0x60), 0));
                fn_1_69010(lbl_1_bss_16CB0, PTR(self, 0x60));
                void* obj = fn_1_68E30(lbl_1_bss_16CB0, target, 1);
                PTR(self, 0x60) = obj;
                U8(PTR(PTR(self, 0x60), 0), 0x108) = 1;
                U8(PTR(PTR(self, 0x60), 0), 0x60) = 0;
                u8 sp[0x10];
                fn_800AAE38(sp, lbl_1_rodata_159C8,
                            lbl_1_rodata_159CC, lbl_1_rodata_159CC);
                fn_1_6C3A8(PTR(self, 0x60), sp);
                fn_80112E94(PTR(self, 0x5C), PTR(PTR(self, 0x60), 0));
            }
        }
    }

    f32 flash = F32(self, 0x154);
    if (flash > lbl_1_rodata_159CC) {
        u32 timer = U32(PTR(lbl_1_bss_84C0, 4), 8);
        F32(self, 0x154) = flash - lbl_1_rodata_15A14 * (f32)timer;
    }

    {
        void* obj = fn_1_20900(lbl_1_bss_7178, 0);
        if (obj != 0) {
            s32 r = ((VFn32)(*(void***)obj)[0x34 / 4])(obj, 0x20);
            if (r > 0) {
                F32(self, 0x154) = lbl_1_rodata_159E0;
            }
        }
    }

    if (PTR(self, 0x60) != 0) {
        s32 count = fn_1_6C2FC(PTR(self, 0x60), PTR(PTR(self, 0x60), 0x40));
        if (count != 0) {
            s32 base = U32(self, 0x148);
            s32 frames = U32(PTR(lbl_1_bss_84C0, 4), 0xC);
            s32 total = base + frames;
            fn_1_6C054(PTR(self, 0x60), lbl_1_rodata_15A00, total, base,
                       (f32)(s32)((u32)total % (u32)count) / (f32)count);
        }
    }

    if (U8(self, 0xF8) != 0) {
        U8(self, 0xF8) = 0;
        void* obj = PTR(self, 0xF4);
        void* vt = PTR(obj, 4);
        ((void (*)(void*, s32))((void**)vt)[0x2C / 4])(obj, 1);
        f32 sp[2];
        sp[0] = lbl_1_rodata_159D4;
        sp[1] = lbl_1_rodata_159D4;
        fn_1_ED1D4(PTR(self, 0xF4), sp);
        F32(self, 0x108) = F32(self, 0x30);
        F32(self, 0x10C) = F32(self, 0x34);
        F32(self, 0x110) = F32(self, 0x38);
    }

    fn_1_EB95C(self);

    s32 sum = 0;
    for (s32 i = 1; i < 0x10; i++) {
        if (fn_1_EC524(self, U32(self, 0xE8), i) != 0) {
            sum += fn_1_7FF50(lbl_1_bss_1ED2C, i);
            if (i == (s32)U32(lbl_1_bss_1ED2C, 0x19C) ||
                (U32(lbl_1_bss_1ED2C, 0x198) > 0 &&
                 i == (s32)U32(lbl_1_bss_1ED2C, 0x188))) {
                sum -= 1;
            }
        }
    }

    char text[0x28];
    sprintf(text, (char*)(lbl_1_data_13528 + 0x228), sum);
    fn_1_EDD8C(PTR(self, 0xF4), text);

    {
        f32 x = F32(self, 0x30);
        f32 y = F32(self, 0x34);
        f32 z = F32(self, 0x38);
        f32 vx = x + lbl_1_rodata_15A0C;
        f32 vy = y - lbl_1_rodata_15A10;
        f32 pos[3];
        pos[0] = vx;
        pos[1] = vy;
        pos[2] = z;
        fn_1_ED0E8(PTR(self, 0xF4), pos, vx, z);
    }

    {
        void* obj = PTR(self, 0xF4);
        void* vt = PTR(obj, 4);
        ((void (*)(void*))((void**)vt)[0x20 / 4])(obj);
    }

    fn_1_EB5AC(self);
    fn_1_EB194(self);
}
