// main_rel unit .text 0x77A4C-0x77B40
// Reads eight row values of the reader found by fn_1_6EE4 (rows 3, 4 and 7..14)
// into self+0x14..0x3C, closes the reader via vtable slot 0x2C and sets self+0x10.
typedef signed long s32;
typedef unsigned long u32;
typedef unsigned char u8;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* lbl_1_bss_E78;
extern "C" char* fn_1_77C64(void* self);
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" u32 __cvt_fp2unsigned(double);
extern "C" f32 lbl_1_rodata_14930;

typedef void (*FnSet)(void*, void*);

extern "C" void fn_1_77A4C(char* self) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, fn_1_77C64(self));
    *(u32*)(self + 0x14) = __cvt_fp2unsigned(lbl_1_rodata_14930 * fn_1_1798B0(r, 3, 0));
    *(u32*)(self + 0x18) = *(u32*)(self + 0x14);
    *(u32*)(self + 0x1C) = __cvt_fp2unsigned(lbl_1_rodata_14930 * fn_1_1798B0(r, 4, 0));
    for (s32 i = 0; i < 8; i++) {
        *(f32*)(self + 0x20 + i * 4) = fn_1_1798B0(r, i + 7, 0);
    }
    fn_1_179630(r, -1);
    void* obj = *(void**)r;
    VCALL(FnSet, obj, 0x2C)(obj, r);
    self[0x10] = 1;
}
