// REL unit .text 0xFB228..0xFB8B4 (HUD): the item-config table reader.
// fn_1_FB228 registers the CSV, fn_1_FB294 fills the 0x98-byte parameter
// object from it (radians for the three angle fields), fn_1_FB640 maps the
// CSV row names to fields, fn_1_FB794/fn_1_FB7F4/fn_1_FB850 forward the
// update/show/hide calls to the two owned child objects.
// Every field offset, call argument and data symbol was read from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_0fb228.s).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, offsets, virtual
// slots and data references; only register allocation and scheduling differ.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define F(p, o) (*(f32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))

typedef void (*VFn)(void*, s32);
typedef void (*VFn3)(void*, void*, void*);
#define VFN(o, slot) (*(VFn*)((u8*)(o) + (slot)))
#define VFN3(o, slot) (*(VFn3*)((u8*)(o) + (slot)))

extern "C" void* lbl_1_bss_730;
extern "C" void* lbl_1_bss_E78;
extern "C" char lbl_1_data_14C60[];
extern "C" u8 lbl_1_data_14C78[];

extern "C" s32 fn_1_136A10(void* a, s32 b);
extern "C" void fn_1_179630(void* a, s32 b);
extern "C" s32 fn_1_179780(void* a, s32 row, s32 col);
extern "C" f32 fn_1_1798B0(void* a, s32 b, s32 c);
extern "C" void fn_1_6DD8(void* mgr, void* name, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
extern "C" void* fn_1_6EE4(void* mgr, void* name, void* out);
extern "C" void fn_1_EA2F4(void* self, void* name, void* value);
extern "C" void fn_1_EA394(void* a, void* field);
extern "C" void fn_1_EA444(void* a, void* field);
extern "C" void fn_1_EA4AC(void* a, void* field);
extern "C" int strcmp(const char* a, const char* b);

extern "C" void fn_1_FB228(void) {
    s32 sp8;
    s32 r3 = fn_1_136A10(P(lbl_1_bss_730, 0x54), 1);
    sp8 = 0;
    fn_1_6DD8(lbl_1_bss_E78, lbl_1_data_14C60, r3, 0, 0, 0, 0, 0, 0);
}

extern "C" void fn_1_FB294(void* self) {
    void*** tab = (void***)fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_14C60, &lbl_1_bss_E78);
    fn_1_179780(tab, 0, 0);
    F(self, 0x4) = fn_1_1798B0(tab, 1, 0);
    F(self, 0x8) = fn_1_1798B0(tab, 2, 0);
    F(self, 0xC) = fn_1_1798B0(tab, 3, 0);
    F(self, 0x10) = fn_1_1798B0(tab, 4, 0);
    F(self, 0x14) = fn_1_1798B0(tab, 5, 0);
    F(self, 0x18) = fn_1_1798B0(tab, 6, 0);
    F(self, 0x1C) = fn_1_1798B0(tab, 7, 0);
    F(self, 0x20) = 0.017453292f * fn_1_1798B0(tab, 8, 0);
    F(self, 0x24) = 0.017453292f * fn_1_1798B0(tab, 9, 0);
    F(self, 0x28) = fn_1_1798B0(tab, 0xA, 0);
    F(self, 0x2C) = fn_1_1798B0(tab, 0xB, 0);
    F(self, 0x30) = fn_1_1798B0(tab, 0xC, 0);
    F(self, 0x34) = fn_1_1798B0(tab, 0xD, 0);
    F(self, 0x38) = fn_1_1798B0(tab, 0xE, 0);
    F(self, 0x3C) = fn_1_1798B0(tab, 0xF, 0);
    F(self, 0x40) = fn_1_1798B0(tab, 0x10, 0);
    F(self, 0x44) = fn_1_1798B0(tab, 0x11, 0);
    F(self, 0x48) = fn_1_1798B0(tab, 0x12, 0);
    F(self, 0x4C) = fn_1_1798B0(tab, 0x13, 0);
    F(self, 0x50) = fn_1_1798B0(tab, 0x14, 0);
    F(self, 0x54) = fn_1_1798B0(tab, 0x15, 0);
    F(self, 0x58) = fn_1_1798B0(tab, 0x16, 0);
    F(self, 0x5C) = fn_1_1798B0(tab, 0x17, 0);
    F(self, 0x60) = 0.017453292f * fn_1_1798B0(tab, 0x18, 0);
    F(self, 0x64) = 0.017453292f * fn_1_1798B0(tab, 0x19, 0);
    F(self, 0x68) = 0.017453292f * fn_1_1798B0(tab, 0x1A, 0);
    F(self, 0x6C) = fn_1_1798B0(tab, 0x1B, 0);
    F(self, 0x70) = fn_1_1798B0(tab, 0x1C, 0);
    F(self, 0x74) = fn_1_1798B0(tab, 0x1D, 0);
    F(self, 0x78) = fn_1_1798B0(tab, 0x1E, 0);
    F(self, 0x7C) = fn_1_1798B0(tab, 0x1F, 0);
    F(self, 0x80) = fn_1_1798B0(tab, 0x20, 0);
    F(self, 0x84) = fn_1_1798B0(tab, 0x21, 0);
    F(self, 0x88) = fn_1_1798B0(tab, 0x22, 0);
    F(self, 0x8C) = fn_1_1798B0(tab, 0x23, 0);
    F(self, 0x90) = fn_1_1798B0(tab, 0x24, 0);
    F(self, 0x94) = fn_1_1798B0(tab, 0x25, 0);
    fn_1_179630(tab, -1);
    VFN(*(void**)*tab, 0x2C)(*tab, (s32)tab);
}

extern "C" void fn_1_FB640(void* self, void* arg1, void* arg2) {
    fn_1_EA2F4(self, arg1, arg2);
    if (strcmp((char*)arg1, (char*)lbl_1_data_14C78 + 0xC0) == 0) {
        fn_1_EA4AC(arg2, (u8*)self + 0x28);
        return;
    }
    if (strcmp((char*)arg1, (char*)lbl_1_data_14C78 + 0xCC) == 0) {
        fn_1_EA4AC(arg2, (u8*)self + 0x34);
        return;
    }
    if (strcmp((char*)arg1, (char*)lbl_1_data_14C78 + 0xD4) == 0) {
        fn_1_EA4AC(arg2, (u8*)self + 0x58);
        return;
    }
    if (strcmp((char*)arg1, (char*)lbl_1_data_14C78 + 0xE4) == 0) {
        fn_1_EA444(arg2, (u8*)self + 0x64);
        return;
    }
    if (strcmp((char*)arg1, (char*)lbl_1_data_14C78 + 0xF4) == 0) {
        fn_1_EA394(arg2, (u8*)self + 0x70);
        return;
    }
    if (strcmp((char*)arg1, (char*)lbl_1_data_14C78 + 0x100) == 0) {
        fn_1_EA394(arg2, (u8*)self + 0x74);
        return;
    }
    VFN3(P(P(self, 0x20), 0x4), 0xC)(P(self, 0x20), arg1, arg2);
    VFN3(P(P(self, 0x24), 0x4), 0xC)(P(self, 0x24), arg1, arg2);
}

extern "C" void fn_1_FB850(void* self, s8 arg1);

extern "C" void fn_1_FB794(void* self, s32 arg1) {
    VFN(P(P(self, 0x20), 0x4), 0x10)(P(self, 0x20), arg1);
    VFN(P(P(self, 0x24), 0x4), 0x10)(P(self, 0x24), arg1);
}

extern "C" void fn_1_FB7F4(void* self) {
    VFN(P(P(self, 0x20), 0x4), 0x14)(P(self, 0x20), 0);
    VFN(P(P(self, 0x24), 0x4), 0x14)(P(self, 0x24), 0);
    fn_1_FB850(self, 0);
}

extern "C" void fn_1_FB850(void* self, s8 arg1) {
    B(self, 0x6C) = arg1;
    VFN(P(P(self, 0x20), 0x4), 0x2C)(P(self, 0x20), 0);
    VFN(P(P(self, 0x24), 0x4), 0x2C)(P(self, 0x24), arg1);
}
