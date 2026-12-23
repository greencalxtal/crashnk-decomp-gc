// REL unit .text 0x22E868..0x22E8E4: if the byte at +0x10 is zero,
// return the pooled float; else if +0x12 is zero and +0x11 is set,
// call vtable slot +0x78, set +0x12 and clear +0x11; return the
// float at +0x24.

typedef unsigned char u8;
typedef float f32;

extern float lbl_1_rodata_17A28;

extern "C" f32 fn_1_22E868(void* self) {
    char* p = (char*)self;
    if (*(u8*)(p + 0x10) == 0) {
        return lbl_1_rodata_17A28;
    }
    if ((*(u8*)(p + 0x12) == 0) & *(u8*)(p + 0x11)) {
        ((void (**)(void*))*(void**)p)[0x78 / 4]((void*)p);
        *(u8*)(p + 0x12) = 1;
        *(u8*)(p + 0x11) = 0;
    }
    return *(f32*)(p + 0x24);
}
