// REL unit .text 0x5B938..0x5BD04 (hot census function, docs/CENSUS.md).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): item-box animation update.
// Lazily initialises the static timing/scale vectors in lbl_1_bss_13AE8, runs
// the open/close timer that drives the widget scale through fn_800AD840, and
// hands the result to the two widget objects through fn_1_184708. Offsets and
// calls from the retail disassembly (tu_05b378.s).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

extern "C" {
void* fn_1_68E30(void*, void*, s32, void*);
void fn_1_6C33C(void*, void*);
void fn_1_6C3A8(void*, void*);
void fn_1_6C4C0(void*);
void fn_1_69010(void*, ...);
void fn_1_184708(void*, void*);
void fn_800AD840(f32*, const f32*, const f32*, f32, ...);
}

extern u8 lbl_1_bss_13AE8[];
extern void* lbl_1_bss_16CB0;
extern void* lbl_1_bss_84C0;
extern u8 lbl_1_data_B9D8[];

static inline u8* B(void* p, u32 off) { return (u8*)p + off; }
static inline s32 ms() { return *(s32*)B(*(void**)B(lbl_1_bss_84C0, 4), 8); }

static void init3(u32 flag_off, u32 vec_off, f32 v) {
    if (*(s8*)B(lbl_1_bss_13AE8, flag_off) != 0) return;
    *(s8*)B(lbl_1_bss_13AE8, flag_off) = 1;
    *(f32*)B(lbl_1_bss_13AE8, vec_off) = v;
    *(f32*)B(lbl_1_bss_13AE8, vec_off + 4) = v;
    *(f32*)B(lbl_1_bss_13AE8, vec_off + 8) = v;
}

extern "C" void fn_1_5B938(void* self) {
    if (*(s8*)B(lbl_1_bss_13AE8, 0x77C) == 0) {
        *(s32*)B(lbl_1_bss_13AE8, 0x778) = 0x3E8;
        *(s8*)B(lbl_1_bss_13AE8, 0x77C) = 1;
    }
    if (*(s8*)B(lbl_1_bss_13AE8, 0x784) == 0) {
        *(s32*)B(lbl_1_bss_13AE8, 0x780) = 0xC8;
        *(s8*)B(lbl_1_bss_13AE8, 0x784) = 1;
    }
    init3(0x785, 0x788, 1.0f);
    init3(0x794, 0x798, 0.1f);
    init3(0x7A4, 0x7A8, 1.0f);
    init3(0x7B4, 0x7B8, 0.08f);

    u32 active = 0;
    void* scene = *(void**)B(self, 8);
    f32 span;
    if (*(u8*)B(scene, 0x99) != 0) {
        if (*(u8*)B(self, 0xC74) == 0) {
            *(u8*)B(self, 0xC74) = 1;
            *(u8*)B(*(void**)B(self, 0x38), 0xF8) = 1;
            void* p40 = *(void**)B(self, 0x40);
            if (p40 != 0) *(u8*)B(p40, 0xF8) = 1;
            *(s32*)B(self, 0xC78) = *(s32*)B(lbl_1_bss_13AE8, 0x780);
        } else {
            s32 t = *(s32*)B(self, 0xC78);
            if (t != 0) {
                t -= ms();
                *(s32*)B(self, 0xC78) = t;
                if (t <= 0) *(s32*)B(self, 0xC78) = 0;
            }
        }
        active = 1;
        span = (f32)*(s32*)B(lbl_1_bss_13AE8, 0x780);
    } else if (*(u8*)B(self, 0xC74) != 0) {
        if (*(void**)B(self, 0x48) == 0) {
            *(void**)B(self, 0x48) = fn_1_68E30(lbl_1_bss_16CB0, lbl_1_data_B9D8, 0,
                                                &lbl_1_bss_16CB0);
        }
        fn_1_6C33C(*(void**)B(self, 0x48), B(self, 0x58));
        fn_1_6C3A8(*(void**)B(self, 0x48), B(self, 0x64));
        fn_1_6C4C0(*(void**)B(self, 0x48));
        s32 t = *(s32*)B(self, 0xC78);
        active = 1;
        if (t < *(s32*)B(lbl_1_bss_13AE8, 0x778)) {
            t += ms();
            *(s32*)B(self, 0xC78) = t;
            if (t >= *(s32*)B(lbl_1_bss_13AE8, 0x778)) {
                *(s32*)B(self, 0xC78) = *(s32*)B(lbl_1_bss_13AE8, 0x780);
                *(u8*)B(*(void**)B(self, 0x38), 0xF8) = 0;
                void* p40 = *(void**)B(self, 0x40);
                if (p40 != 0) *(u8*)B(p40, 0xF8) = 0;
            }
        }
        span = (f32)*(s32*)B(lbl_1_bss_13AE8, 0x778);
    } else if (*(void**)B(self, 0x48) != 0) {
        fn_1_69010(lbl_1_bss_16CB0, *(void**)B(self, 0x48));
        *(void**)B(self, 0x48) = 0;
    }

    if (active != 0) {
        f32 frac = 1.0f - (f32)*(s32*)B(self, 0xC78) / span;
        f32 s1[3];
        f32 s2[3];
        fn_800AD840(s1, (f32*)B(lbl_1_bss_13AE8, 0x788), (f32*)B(lbl_1_bss_13AE8, 0x798),
                    frac, 1.0f);
        fn_800AD840(s2, (f32*)B(lbl_1_bss_13AE8, 0x7A8), (f32*)B(lbl_1_bss_13AE8, 0x7B8),
                    frac);
        void* o1 = *(void**)*(void**)B(self, 0x38);
        *(f32*)B(o1, 0xEC) = s1[0];
        *(f32*)B(o1, 0xF0) = s1[1];
        *(f32*)B(o1, 0xF4) = s1[2];
        fn_1_184708(*(void**)B(o1, 0x1C), o1);
        void* w2 = *(void**)B(self, 0x40);
        if (w2 != 0) {
            void* o2 = *(void**)w2;
            *(f32*)B(o2, 0xEC) = s2[0];
            *(f32*)B(o2, 0xF0) = s2[1];
            *(f32*)B(o2, 0xF4) = s2[2];
            fn_1_184708(*(void**)B(o2, 0x1C), o2);
        }
    }
}
