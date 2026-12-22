// REL unit .text 0xEA9AC..0xEB194 (HUD): the crystal/score HUD element.
// fn_1_EA9AC creates its drawable through fn_1_68E30 and configures it,
// fn_1_EAA84 is the constructor (base init, owned handle at +0x5C, the
// 0xE4..0x158 parameter block and the text child from fn_1_E56D0),
// fn_1_EAC6C the destructor and fn_1_EADD8 the text/parameter callback that
// maps names to fields.
// Every field offset, call argument and data symbol was read from the
// retail disassembly (build/GCNE7D/main_rel/asm/auto/tu_0ea9ac.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
#define HREF(o) (*(s32*)((u8*)(o) + 4))
#define REL(o) do { if (o) { HREF(o) -= 1; if (!(HREF(o) & 0x7FFFFF)) fn_800590E4(o); } } while (0)

typedef void (*VFn)(void*, void*);
typedef void (*VFn3)(void*, void*, void*);
typedef void* (*VFnR)(void*, void*, s32);
#define VFN(o, slot) (*(VFn*)((u8*)(o) + (slot)))
#define VFN3(o, slot) (*(VFn3*)((u8*)(o) + (slot)))
#define VFNR(o, slot) (*(VFnR*)((u8*)(o) + (slot)))

extern "C" void* lbl_1_bss_16CB0;
extern "C" s32 lbl_1_bss_3AEC0;
extern "C" s8 lbl_1_bss_3BFC1;
extern "C" s32 lbl_1_bss_43CDC;
extern "C" void* lbl_1_bss_730;
extern "C" u8 lbl_1_data_13528[];
extern "C" char lbl_1_data_135F0[];
extern "C" char lbl_1_data_13600[];
extern "C" u8 lbl_1_data_13608[];
extern "C" u8 lbl_1_data_138C0[];
extern "C" u8 lbl_1_data_138F8[];
extern "C" f32 lbl_1_rodata_159D8;
extern "C" f32 lbl_1_rodata_159DC;
extern "C" f32 lbl_1_rodata_159E0;
extern "C" f32 lbl_1_rodata_159E4;

extern "C" void fn_1_1031B8(void* a, void* b, s32 c, s32 d, s32 e, void* f, f32 g, f32 h);
extern "C" void fn_1_13A3B0(void* dst, void* src, s32 max, s32 n);
extern "C" void** fn_1_68E30(void* mgr, void* name, s32 a);
extern "C" void fn_1_69010(void* mgr, void* obj);
extern "C" void fn_1_6C0D8(void* a);
extern "C" void fn_1_6C160(void* a, s32 b, s32 c);
extern "C" void fn_1_6C3A8(void* a, void* b);
extern "C" void fn_1_EA394(void* a, void* out);
extern "C" void fn_1_EA3EC(void* a, void* field);
extern "C" void fn_1_EA52C(void* a, void* field);
extern "C" void fn_1_EFBC4(void* self, void* mgr);
extern "C" void fn_1_EFC8C(void* a, s32 b);
extern "C" void fn_1_EFDCC(void*, void*, void*);
extern "C" void fn_80006E00(void* a);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void fn_800590E4(void*);
extern "C" void fn_800AAE38(void* out, void* a, void** b, s32 c, f32 d, f32 e, f32 f);
extern "C" void fn_80112E94(void* a, void* b);
extern "C" void fn_8011318C(void* a, s32 b);
extern "C" void* fn_801134F8(s32 a);
extern "C" void* fn_1_E56D0(s32 a, char* text, s32* bss, s32 b, f32* c, f32* d, f32* e, f32* f, f32 g, f32 h, f32 i);

extern "C" void fn_1_EA9AC(void* self) {
    u8 sp8[0x10];
    if (P(self, 0x60) == 0) {
        void** h;
        void* draw;
        P(self, 0x60) = fn_1_68E30(lbl_1_bss_16CB0, (u8*)self + 0x64, 1);
        h = (void**)P(self, 0x60);
        B(*h, 0x108) = 1;
        draw = *h;
        B(draw, 0x60) = 0;
        fn_800AAE38(sp8, draw, h, 1, 1.5707964f, 0.0f, 0.0f);
        fn_1_6C3A8(P(self, 0x60), sp8);
        if (fn_8003D81C((u8*)self + 0x64, lbl_1_data_135F0) == 0)
            fn_1_6C160(P(self, 0x60), 1, 0);
        fn_80112E94(P(self, 0x5C), *h);
    }
    fn_1_6C0D8(P(self, 0x60));
}

extern "C" void* fn_1_EAA84(void* self, void* mgr) {
    fn_1_EFBC4(self, mgr);
    P(self, 0x4) = lbl_1_data_138F8;
    P(self, 0x5C) = 0;
    W(self, 0x60) = 0;
    REL(P(self, 0x5C));
    P(self, 0x5C) = fn_801134F8(W(lbl_1_bss_730, 0x70));
    P(self, 0x4) = lbl_1_data_138C0;
    W(self, 0xE4) = 0;
    F(self, 0xEC) = 0.0f;
    B(self, 0xF0) = 0;
    B(self, 0xF8) = 1;
    W(self, 0xFC) = 2;
    F(self, 0x100) = 0.0f;
    F(self, 0x104) = 0.0f;
    F(self, 0x114) = 0.225f;
    F(self, 0x118) = 1.0f;
    F(self, 0x11C) = 1.5f;
    F(self, 0x120) = 12.0f;
    B(self, 0x124) = 0;
    F(self, 0x128) = 0.0f;
    F(self, 0x12C) = 0.0f;
    F(self, 0x130) = 0.0f;
    F(self, 0x134) = 5.0f;
    F(self, 0x138) = 0.3f;
    W(self, 0x13C) = 2;
    W(self, 0x140) = 7;
    W(self, 0x144) = 0xB;
    P(self, 0xF4) = fn_1_E56D0(lbl_1_bss_3AEC0, lbl_1_data_13600, &lbl_1_bss_3AEC0, 7,
                               &lbl_1_rodata_159E4, &lbl_1_rodata_159E0,
                               &lbl_1_rodata_159DC, &lbl_1_rodata_159D8,
                               5.0f, 12.0f, 0.0f);
    VFN(P(P(self, 0xF4), 0x4), 0x10)(P(self, 0xF4), (void*)lbl_1_bss_3AEC0);
    lbl_1_bss_3BFC1 = 0;
    P(self, 0x148) = VFNR(P(lbl_1_bss_730, 0x98), 0x1C)((u8*)lbl_1_bss_730 + 0x98, 0, 0x3E8);
    W(self, 0x14C) = 0x2EE;
    W(self, 0x150) = 0;
    F(self, 0x154) = 0.0f;
    W(self, 0x158) = 0;
    return self;
}

extern "C" void* fn_1_EAC6C(void* self, s16 arg1) {
    if (self != 0) {
        P(self, 0x4) = lbl_1_data_138C0;
        {
            s32* h = (s32*)P(self, 0xE4);
            if (h != 0) {
                fn_8011318C(P(self, 0x5C), *h);
                fn_1_69010(lbl_1_bss_16CB0, P(self, 0xE4));
                fn_1_1031B8((void*)lbl_1_bss_43CDC, lbl_1_data_13608, 0, 0, 0,
                            &lbl_1_bss_43CDC, 0.0f, 1.0f);
            }
        }
        if (self != 0) {
            P(self, 0x4) = lbl_1_data_138F8;
            {
                s32* h = (s32*)P(self, 0x60);
                if (h != 0) {
                    fn_8011318C(P(self, 0x5C), *h);
                    fn_1_69010(lbl_1_bss_16CB0, P(self, 0x60));
                }
            }
            REL(P(self, 0x5C));
            P(self, 0x5C) = 0;
            if ((u8*)self + 0x5C != 0)
                REL(P(self, 0x5C));
            fn_1_EFC8C(self, 0);
        }
        if (arg1 > 0)
            fn_80006E00(self);
    }
    return self;
}

extern "C" void fn_1_EADD8(void* self, void* arg1, void* arg2) {
    s32 sp8;
    fn_1_EFDCC(self, arg1, arg2);
    if (fn_8003D81C(arg1, lbl_1_data_13528 + 0xC0) == 0) {
        fn_1_13A3B0((u8*)self + 0x64, arg2, 0x80, 0x80);
    }
    if (fn_8003D81C(arg1, lbl_1_data_13528 + 0xF4) == 0) {
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0xFC) == 0) { W(self, 0xE8) = 1; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x104) == 0) { W(self, 0xE8) = 2; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x10C) == 0) { W(self, 0xE8) = 0; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x110) == 0) { W(self, 0xE8) = 3; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x11C) == 0) { W(self, 0xE8) = 4; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x12C) == 0) { W(self, 0xE8) = 5; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x138) == 0) { W(self, 0xE8) = 6; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x144) == 0) { W(self, 0xE8) = 7; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x150) == 0) { W(self, 0xE8) = 8; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x160) == 0) { W(self, 0xE8) = 9; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x16C) == 0) { W(self, 0xE8) = 0xA; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x178) == 0) { W(self, 0xE8) = 0xB; return; }
        if (fn_8003D81C(arg2, lbl_1_data_13528 + 0x180) == 0) { W(self, 0xE8) = 0xC; }
    } else {
        if (fn_8003D81C(arg1, lbl_1_data_13528 + 0x18C) == 0 ||
            fn_8003D81C(arg1, lbl_1_data_13528 + 0x194) == 0 ||
            fn_8003D81C(arg1, lbl_1_data_13528 + 0x19C) == 0 ||
            fn_8003D81C(arg1, lbl_1_data_13528 + 0x1A8) == 0) {
            VFN3(P(P(self, 0xF4), 0x4), 0xC)(P(self, 0xF4), arg1, arg2);
            return;
        }
        if (fn_8003D81C(arg1, lbl_1_data_13528 + 0x1B4) == 0) { fn_1_EA3EC(arg2, (u8*)self + 0x114); return; }
        if (fn_8003D81C(arg1, lbl_1_data_13528 + 0x1C0) == 0) { fn_1_EA3EC(arg2, (u8*)self + 0x118); return; }
        if (fn_8003D81C(arg1, lbl_1_data_13528 + 0x1CC) == 0) { fn_1_EA3EC(arg2, (u8*)self + 0x11C); return; }
        if (fn_8003D81C(arg1, lbl_1_data_13528 + 0x1DC) == 0) { fn_1_EA3EC(arg2, (u8*)self + 0x120); return; }
        if (fn_8003D81C(arg1, lbl_1_data_13528 + 0x1E8) == 0) {
            fn_1_EA394(arg2, &sp8);
            B(self, 0x124) = (sp8 != 0);
            return;
        }
        if (fn_8003D81C(arg1, lbl_1_data_13528 + 0x1F0) == 0) { fn_1_EA52C(arg2, (u8*)self + 0x128); return; }
        if (fn_8003D81C(arg1, lbl_1_data_13528 + 0x1FC) == 0) { fn_1_EA3EC(arg2, (u8*)self + 0x134); return; }
        if (fn_8003D81C(arg1, lbl_1_data_13528 + 0x208) == 0) { fn_1_EA3EC(arg2, (u8*)self + 0x138); }
    }
}
