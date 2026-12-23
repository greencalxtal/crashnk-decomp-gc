// REL unit .text 0x89DC0..0x89E68 (fn_1_89DC0): fills the seven-entry u32 table
// at self+0xc from the reader (key from fn_1_89F40) at rows 0xb.., column 2,
// then closes the reader via vtable slot 0x2C and sets self+0x9.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* lbl_1_bss_E78;
extern "C" u32 fn_1_89F40();
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" s32 fn_1_179780(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);

typedef void (*FnSet)(void*, void*);

extern "C" void fn_1_89DC0(char* self) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, (char*)fn_1_89F40());
    for (s32 i = 0; i < 7; i++) {
        *(s32*)(*(char**)(self + 0xc) + i * 4) = fn_1_179780(r, i + 0xb, 2);
    }
    fn_1_179630(r, -1);
    void* obj = *(void**)r;
    VCALL(FnSet, obj, 0x2c)(obj, r);
    self[9] = 1;
}
