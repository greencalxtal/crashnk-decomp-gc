// main_rel unit .text 0x42728-0x4275C: save slot entry constructor.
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

}

extern "C" void fn_1_42728(void* e)
{
    S(e, 0x40) = -1;
    S(e, 0x4C) = -1;
    S(e, 0x58) = -1;
    S(e, 0x64) = -1;
    B(e, 0x0) = 0;
    B(e, 0x20) = 0;
    B(e, 0x44) = 0;
    B(e, 0x50) = 0;
    B(e, 0x5C) = 0;
    B(e, 0x68) = 0;
}
