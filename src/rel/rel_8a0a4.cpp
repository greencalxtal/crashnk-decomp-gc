// REL unit .text 0x8A0A4..0x8A268 (fn_1_8A0A4): reads seven bytes (rows 1..7),
// three floats (rows 8..10) from the reader found by fn_1_8A2B0, stores them at
// self+0xa..0x1c, closes the reader via vtable slot 0x2C and sets self+0x9.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* lbl_1_bss_E78;
extern "C" u32 fn_1_8A2B0();
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" u8 fn_1_179CDC(void* reader, s32 line, s32 column, s32 arg);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);

typedef void (*FnSet)(void*, void*);

extern "C" void fn_1_8A0A4(char* self) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, (char*)fn_1_8A2B0());
    for (s32 i = 1; i <= 7; i++) {
        self[9 + i] = fn_1_179CDC(r, i, 0, 0);
    }
    *(f32*)(self + 0x14) = fn_1_1798B0(r, 8, 0);
    *(f32*)(self + 0x18) = fn_1_1798B0(r, 9, 0);
    *(f32*)(self + 0x1c) = fn_1_1798B0(r, 10, 0);
    fn_1_179630(r, -1);
    void* obj = *(void**)r;
    VCALL(FnSet, obj, 0x2c)(obj, r);
    self[9] = 1;
}
