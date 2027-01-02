// REL unit .text 0x89AF4..0x89BA8 (fn_1_89AF4): initialises the object (owner,
// vtable F738, flags) and fills three slots at +0xc/+0x10/+0x14 with 0x6C-byte
// allocations from the owner's vtable slot 0x20.
#include "ig/ig_vtable_header.h"

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
// owner vtable: vptr at 0, alloc is slot +0x20 (six dummies put it at 8 + 4 * 6)
struct OwnerVt {
    IG_MWCC_VT_HEADER();
    virtual void v08(); virtual void v0C(); virtual void v10(); virtual void v14();
    virtual void v18(); virtual void v1C();
    virtual void* alloc(s32 size, s32 align);
};

extern "C" char lbl_1_data_F738[];

extern "C" void* fn_1_89AF4(void* obj, void* owner) {
    char* o = (char*)obj;
    *(void**)o = owner;
    *(char**)(o + 4) = lbl_1_data_F738;
    o[8] = 0;
    o[9] = 0;
    *(void**)(o + 0xc) = ((OwnerVt*)owner)->alloc(0x6c, 4);
    *(void**)(o + 0x10) = ((OwnerVt*)owner)->alloc(0x6c, 4);
    *(void**)(o + 0x14) = ((OwnerVt*)owner)->alloc(0x6c, 4);
    return obj;
}
