// main_rel unit .text 0x426BC-0x42728: static initialiser for the save slot table.
// Offsets, calls and data references were read from the retail disassembly.

typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define W(p, o) (*(u32*)((u8*)(p) + (o)))
#define S(p, o) (*(s32*)((u8*)(p) + (o)))
#define P(p, o) (*(void**)((u8*)(p) + (o)))
#define B(p, o) (*(u8*)((u8*)(p) + (o)))
// VT: object vtable at +4; VT0: vtable at +0
#define VT(o, off) (*(void**)(*(u8**)((u8*)(o) + 4) + (off)))
#define VT0(o, off) (*(void**)(*(u8**)(o) + (off)))

extern "C" {
    extern f32 __float_epsilon[];
    extern f32 __float_max[];
    extern f32 __float_min[];
    extern u8 lbl_1_bss_D280[];
    void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
    void fn_1_42728(void* e);
}

extern "C" void fn_1_426BC(void)
{
    *(f32*)(lbl_1_bss_D280 + 0x1C0) = __float_epsilon[0];
    *(f32*)(lbl_1_bss_D280 + 0x1C4) = __float_max[0];
    *(f32*)(lbl_1_bss_D280 + 0x1C8) = __float_min[0];
    fn_80007024(lbl_1_bss_D280 + 0x570, (void*)fn_1_42728, 0, 0x70, 4);
}
