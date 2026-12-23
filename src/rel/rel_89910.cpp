// REL unit .text 0x89910..0x89A1C (fn_1_89910): fills three u32 tables at
// self+0xc/0x10/0x14 (27 entries each) from the reader (key from fn_1_89C48)
// at rows 0xb.., columns 2/4/6, scaled by lbl_1_rodata_14AB0; then closes the
// reader via vtable slot 0x2C and sets self+0x9.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* lbl_1_bss_E78;
extern "C" u32 fn_1_89C48();
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);
extern "C" unsigned long __cvt_fp2unsigned(double);
extern "C" const float lbl_1_rodata_14AB0;

typedef void (*FnSet)(void*, void*);

extern "C" void fn_1_89910(char* self) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, (char*)fn_1_89C48());
    f32 scale = lbl_1_rodata_14AB0;
    for (s32 i = 0; i < 0x1b; i++) {
        s32 row = i + 0xb;
        f32 v;
        v = scale * fn_1_1798B0(r, row, 2);
        *(u32*)(*(char**)(self + 0xc) + i * 4) = (u32)__cvt_fp2unsigned(v);
        v = scale * fn_1_1798B0(r, row, 4);
        *(u32*)(*(char**)(self + 0x10) + i * 4) = (u32)__cvt_fp2unsigned(v);
        v = scale * fn_1_1798B0(r, row, 6);
        *(u32*)(*(char**)(self + 0x14) + i * 4) = (u32)__cvt_fp2unsigned(v);
    }
    fn_1_179630(r, -1);
    void* obj = *(void**)r;
    VCALL(FnSet, obj, 0x2c)(obj, r);
    self[9] = 1;
}
