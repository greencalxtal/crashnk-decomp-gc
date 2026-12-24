// main_rel unit .text 0x42540-0x42660: save list iterator callbacks.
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
    extern void* lbl_1_bss_1ED2C;
    s32 fn_1_82D04(void* self, u32 sel, void** out1, u32* out2);
    s32 fn_1_8306C(void* self, u32 sel, void** out1, u32* out2);
    void fn_1_464E0(void* obj, int kind);
}

extern "C" s32 fn_1_42540(void* self)
{
    W(self, 0x14) = 0;
    return 1;
}

extern "C" s32 fn_1_42550(void* self, s32 arg1, s32 flag)
{
    W(self, 0x14) = 0;
    B(self, 0x1D) = flag;
    return 1;
}

extern "C" s32 fn_1_42564(void* self, s32 arg1, s32 arg2, void** out1, u32* out2)
{
    s32 r = fn_1_82D04(lbl_1_bss_1ED2C, W(self, 0x14), out1, out2);
    W(self, 0x14) = W(self, 0x14) + 1;
    return r;
}

extern "C" s32 fn_1_425B4(void* self, s32 arg1, s32 arg2, void** out1, u32* out2)
{
    s32 r;
    if (B(self, 0x1C) != 0 && B(self, 0x1D) == 0 && S(self, 0x14) != 0) {
        *out2 = 0;
        r = 0;
    } else {
        r = fn_1_8306C(lbl_1_bss_1ED2C, W(self, 0x14), out1, out2);
        W(self, 0x14) = W(self, 0x14) + 1;
    }
    return r;
}

extern "C" void fn_1_42638(void* a, void* obj)
{
    fn_1_464E0(obj, 3);
}
