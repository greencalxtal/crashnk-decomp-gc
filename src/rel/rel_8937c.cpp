// REL unit .text 0x8937C..0x89398 (fn_1_8937C): name pointer of the table entry
// selected by the index stored at self+0x20+idx*4.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" void* fn_1_8937C(char* self, s32 idx) {
    char* tab = *(char**)(self + 0x14);
    s32 k = *(s32*)(self + idx * 4 + 0x20);
    return *(void**)(tab + k * 12);
}
