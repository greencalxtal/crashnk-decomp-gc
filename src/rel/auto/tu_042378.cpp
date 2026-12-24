// main_rel unit .text 0x42378-0x423DC: confirm callback.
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
    extern char lbl_1_data_5300[];
    void* fn_1_1A2B38(char* name);
    void fn_1_4B730(void* msg, void* str);
}

extern "C" s32 fn_1_42378(void* a, s32 b, s32 sel)
{
    char* data = lbl_1_data_5300;
    if (sel == 0) {
        fn_1_4B730(data + 0x24C, fn_1_1A2B38(data + 0x25C));
    } else {
        fn_1_4B730(data + 0x24C, fn_1_1A2B38(data + 0x254));
    }
    return 1;
}
