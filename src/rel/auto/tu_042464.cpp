// main_rel unit .text 0x42464-0x42508: slot label formatters.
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
    extern char lbl_1_data_5600[];
    extern char lbl_1_data_5608[];
    extern char lbl_1_data_5614[];
    char* fn_1_4C084(char* msg);
    void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
}

extern "C" void fn_1_42464(void* self, char* buf, s32 n)
{
    char* s = fn_1_4C084(lbl_1_data_5608);
    fn_1_13A2DC(buf, n, lbl_1_data_5600, s, S(self, 0x10) + 1);
}

extern "C" void fn_1_424CC(void* self, s32 arg1, char* buf, s32 n)
{
    fn_1_13A2DC(buf, n, lbl_1_data_5614, S(self, 0x10));
}
