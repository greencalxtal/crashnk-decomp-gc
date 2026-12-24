// main_rel unit .text 0x416D8-0x4179C: highlight one of four text pages.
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
    void fn_8012DC28(void* a, s32 b);
    void fn_8012DC94(void* a, s32 b);
}

extern "C" void fn_1_416D8(void* self, s32 sel)
{
    for (s32 i = 0; i < 4; i++) {
        if (i == sel) {
            B(self, 0x1C) = 1;
            fn_8012DC28(P(self, 0xC), i);
        } else {
            fn_8012DC94(P(self, 0xC), i);
        }
    }
}

extern "C" void fn_1_41748(void* self)
{
    B(self, 0x1C) = 0;
    for (s32 i = 0; i < 4; i++) {
        fn_8012DC94(P(self, 0xC), i);
    }
}
