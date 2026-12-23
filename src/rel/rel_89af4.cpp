// REL unit .text 0x89AF4..0x89BA8 (fn_1_89AF4): initialises the object (owner,
// vtable F738, flags) and fills three slots at +0xc/+0x10/+0x14 with 0x6C-byte
// allocations from the owner's vtable slot 0x20.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" char lbl_1_data_F738[];

typedef void* (*FnAlloc)(void*, s32, s32);

extern "C" void* fn_1_89AF4(void* obj, void* owner) {
    char* o = (char*)obj;
    *(void**)o = owner;
    *(char**)(o + 4) = lbl_1_data_F738;
    o[8] = 0;
    o[9] = 0;
    *(void**)(o + 0xc) = VCALL(FnAlloc, owner, 0x20)(owner, 0x6c, 4);
    *(void**)(o + 0x10) = VCALL(FnAlloc, owner, 0x20)(owner, 0x6c, 4);
    *(void**)(o + 0x14) = VCALL(FnAlloc, owner, 0x20)(owner, 0x6c, 4);
    return obj;
}
