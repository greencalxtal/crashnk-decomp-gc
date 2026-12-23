// REL unit .text 0x894E4..0x89594 (fn_1_894E4): reads three floats (row 1..3)
// from the reader found by name, stores them at self+0xc..0x14, closes the
// reader through its vtable slot 0x2C and sets self+0x9.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* lbl_1_bss_E78;
extern "C" char lbl_1_data_F6BC[];
extern "C" void* fn_1_6EE4(void* g, char* name);
extern "C" f32 fn_1_1798B0(void* reader, s32 row, s32 col);
extern "C" void fn_1_179630(void* reader, s32 flags);

typedef void (*FnSet)(void*, void*);

extern "C" void fn_1_894E4(char* self) {
    void* r = fn_1_6EE4(lbl_1_bss_E78, lbl_1_data_F6BC);
    *(f32*)(self + 0xc) = fn_1_1798B0(r, 1, 0);
    *(f32*)(self + 0x10) = fn_1_1798B0(r, 2, 0);
    *(f32*)(self + 0x14) = fn_1_1798B0(r, 3, 0);
    fn_1_179630(r, -1);
    void* obj = *(void**)r;
    VCALL(FnSet, obj, 0x2c)(obj, r);
    self[9] = 1;
}
