// REL unit .text 0x89E68..0x89ED0 (fn_1_89E68): initialises the object (owner,
// vtable F76C, flags) and fills +0xc with a 0x1C-byte allocation from the
// owner's vtable slot 0x20.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" char lbl_1_data_F76C[];

typedef void* (*FnAlloc)(void*, s32, s32);

extern "C" void* fn_1_89E68(void* obj, void* owner) {
    char* o = (char*)obj;
    *(void**)o = owner;
    *(char**)(o + 4) = lbl_1_data_F76C;
    o[8] = 0;
    o[9] = 0;
    *(void**)(o + 0xc) = VCALL(FnAlloc, owner, 0x20)(owner, 0x1c, 4);
    return obj;
}
