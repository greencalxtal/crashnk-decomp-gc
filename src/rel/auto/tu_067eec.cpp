// main_rel unit .text 0x67EEC-0x68048

typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define S32(p, off) (*(s32*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define F32(p, off) (*(f32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define VFN(o, slot) ((*(void***)(o))[(slot) / 4])

extern "C" char lbl_1_data_D000[];
extern "C" void* lbl_1_bss_84C0;
extern "C" void* lbl_1_bss_27C0;
extern "C" void* lbl_1_bss_1ED2C;

extern "C" void fn_1_5760C(void* self, u32 value);
extern "C" void* fn_1_831A8(void* obj);
extern "C" void* fn_1_4C084(void* msg);
extern "C" s32 fn_8003D81C(void* a, void* b);
extern "C" void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
extern "C" void fn_1_80114(void* sink, const char* text);

extern "C" void fn_1_67EEC(void* self, u32 value) {
    fn_1_5760C(self, value);
    if (U32(self, 0x274) < value) {
        U32(self, 0x274) = value;
    }
    U32(self, 0x170 + S32(self, 0x270) * 4) = U32(PTR(lbl_1_bss_84C0, 0x10), 0xC);
    S32(self, 0x270) = (S32(self, 0x270) + 1) % 64;
    if (value >= 0x32 && S32(lbl_1_bss_27C0, 0x54) == 0) {
        s32 mode = S32(lbl_1_bss_27C0, 0x50);
        if (mode == 20 || (mode >= 2 && mode < 14)) {
            char buf[0x50];
            void* text = fn_1_831A8(lbl_1_bss_1ED2C);
            char* name = lbl_1_data_D000 + 0xC0;
            if (fn_8003D81C(text, fn_1_4C084(lbl_1_data_D000 + 0xC4)) == 0) {
                name = lbl_1_data_D000 + 0xD0;
            } else if (fn_8003D81C(text, fn_1_4C084(lbl_1_data_D000 + 0xD4)) == 0) {
                name = lbl_1_data_D000 + 0xDC;
            }
            fn_1_13A2DC(buf, 0x50, lbl_1_data_D000 + 0xE0, name);
            fn_1_80114(lbl_1_bss_1ED2C, buf);
        }
    }
}
