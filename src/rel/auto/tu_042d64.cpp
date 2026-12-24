// main_rel unit .text 0x42D64-0x42DF0: dialog label formatter.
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
    extern char lbl_1_data_5660[];
    void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
    const char* fn_1_4BF1C(u32 id);
    char* fn_1_4C084(char* msg);
}

extern "C" void fn_1_42D64(void* self, char* buf, s32 n)
{
    char* data = lbl_1_data_5660;
    char unused[0x10];
    fn_1_13A2DC(unused, 0x10, data + 0x15C, S(self, 0x10));
    const char* s = fn_1_4BF1C(S(self, 0x10) + 0x15);
    char* label = fn_1_4C084(data + 0x174);
    fn_1_13A2DC(buf, n, data + 0x16C, label, s);
}
