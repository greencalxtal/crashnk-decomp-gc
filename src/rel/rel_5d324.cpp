// REL unit .text 0x5D324..0x5D5A8 (hot census function, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): creates/releases the two item
// icon objects of the race HUD (at +0x50 and +0x54) and keeps their widget
// state in sync with the scene flags and the player's speed. Offsets, calls
// and arguments from the retail disassembly (tu_05b378.s).

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
void fn_1_611CC(void*, void*, s32);
void fn_1_6103C(void*, void*, s32);
void fn_1_60F48(void*, void*, s32);
void* fn_1_68E30(void*, void*, s32, ...);
void fn_1_69010(void*, void*);
void fn_1_6C160(void*, s32, s32);
void fn_1_6C0D8(void*);
void* fn_1_6C4B4(void*);
void fn_1_6C4C0(void*);
void fn_1_6BF4C(void*, s32);
u8 fn_1_63F6C(void*);
void fn_800A66FC(void*);
}

extern void* lbl_1_bss_16CB0;
extern u8 lbl_1_data_B318[];

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }

extern "C" void fn_1_5D324(void* self) {
    void* scene = *(void**)B(self, 8);
    void* p = *(void**)B(self, 0x50);
    if (p != 0) {
        if (*(u8*)B(scene, 0xB4) == 0) {
            fn_1_611CC(self, p, 0);
            fn_1_69010(lbl_1_bss_16CB0, p);
            *(void**)B(self, 0x50) = 0;
        }
    } else if (*(u8*)B(scene, 0xB4) != 0) {
        p = fn_1_68E30(lbl_1_bss_16CB0, B(lbl_1_data_B318, 0xB6C), 0);
        *(void**)B(self, 0x50) = p;
        fn_1_6C160(p, 4, 0);
        fn_1_6103C(self, p, 0);
    }

    p = *(void**)B(self, 0x54);
    if (p != 0) {
        if (fn_1_63F6C(scene) == 0) {
            fn_1_69010(lbl_1_bss_16CB0, p);
            *(void**)B(self, 0x54) = 0;
        } else {
            if (*(u8*)B(p, 0x1E) == 8) {
                fn_1_60F48(self, p, 0);
                fn_800A66FC(fn_1_6C4B4(p));
                fn_1_6BF4C(p, 0);
                fn_1_6C4C0(p);
            }
            if (*(f32*)B(scene, 0x3C) < 8.0f) {
                fn_1_6C160(p, 0, 0);
            } else {
                fn_1_6C160(p, 7, 0);
            }
        }
        if (*(void**)B(self, 0x54) != 0) fn_1_6C0D8(*(void**)B(self, 0x54));
    } else if (fn_1_63F6C(scene) != 0) {
        switch (*(s32*)B(scene, 0xB8)) {
        case 1: *(void**)B(self, 0x54) = fn_1_68E30(lbl_1_bss_16CB0, B(lbl_1_data_B318, 0xB78), 0); break;
        case 2: *(void**)B(self, 0x54) = fn_1_68E30(lbl_1_bss_16CB0, B(lbl_1_data_B318, 0xBA0), 0); break;
        case 3: *(void**)B(self, 0x54) = fn_1_68E30(lbl_1_bss_16CB0, B(lbl_1_data_B318, 0xB8C), 0); break;
        case 4: *(void**)B(self, 0x54) = fn_1_68E30(lbl_1_bss_16CB0, B(lbl_1_data_B318, 0xBB4), 0); break;
        case 5: *(void**)B(self, 0x54) = fn_1_68E30(lbl_1_bss_16CB0, B(lbl_1_data_B318, 0xBC8), 0); break;
        }
        fn_1_6C160(*(void**)B(self, 0x54), 0, 0);
        fn_1_60F48(self, *(void**)B(self, 0x54), 0);
    }
}
