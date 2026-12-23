// REL unit .text 0x89740..0x89770 (fn_1_89740): initialises a small object
// (owner, vtable F704, two flag bytes, float 0.0 at +0x18, flag at +0x1c).
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" char lbl_1_data_F704[];
extern "C" const float lbl_1_rodata_14AA8;

extern "C" void* fn_1_89740(void* obj, void* owner) {
    char* o = (char*)obj;
    *(void**)o = owner;
    *(char**)(o + 4) = lbl_1_data_F704;
    o[8] = 0;
    o[9] = 0;
    *(f32*)(o + 0x18) = lbl_1_rodata_14AA8;
    o[0x1c] = 0;
    return obj;
}
