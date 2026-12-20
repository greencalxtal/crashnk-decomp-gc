// REL unit .text 0x61418..0x61600: fn_1_61418, a 0xE0-byte object
// constructor. It stores the owner at +0, walks the vtable words at +4
// (CD70, CD54, CD38; the last stays), zeroes/initialises the fields,
// sets +0xC/+0x10/+0x14 to 2500.0f, then asks the owner's allocator
// (vtable slot +0x1C, size 0x2C) for a helper and, if that succeeded,
// initialises it with fn_1_C1ED8(helper, owner); the result goes to +0x88.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same stores and calls,
// scheduling and register colouring are mwcc's own.

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

#define U8(p, off) (*(u8*)((u8*)(p) + (off)))
#define U32(p, off) (*(u32*)((u8*)(p) + (off)))
#define PTR(p, off) (*(void**)((u8*)(p) + (off)))
#define FLT(p, off) (*(float*)((u8*)(p) + (off)))
#define V1C(obj, size) (((void* (*)(void*, u32))(*(void***)(obj))[0x1C / 4])(obj, size))

extern "C" {
extern char lbl_1_data_CD38;
extern char lbl_1_data_CD54;
extern char lbl_1_data_CD70;
extern void* fn_1_C1ED8(void* helper, void* owner);
}

extern "C" void* fn_1_61418(void* self, void* owner, s16 id) {
    PTR(self, 0x0) = owner;
    PTR(self, 0x4) = &lbl_1_data_CD70;
    *(s16*)((u8*)self + 0x8) = id;
    PTR(self, 0x4) = &lbl_1_data_CD54;
    U32(self, 0x1C) = 0;
    PTR(self, 0x4) = &lbl_1_data_CD38;
    U8(self, 0x20) = 0;
    U32(self, 0x24) = 0;
    U8(self, 0x28) = 0;
    U8(self, 0x29) = 0;
    U8(self, 0x2A) = 0;
    U32(self, 0x2C) = 0;
    U8(self, 0x30) = 0;
    U8(self, 0x31) = 0;
    U8(self, 0x32) = 0;
    U8(self, 0x33) = 0;
    U8(self, 0x34) = 0;
    U8(self, 0x35) = 0;
    U8(self, 0x36) = 0;
    U8(self, 0x37) = 0;
    U8(self, 0x38) = 0;
    FLT(self, 0x3C) = 0.0f;
    U8(self, 0x40) = 0;
    U8(self, 0x41) = 0;
    U8(self, 0x42) = 0;
    FLT(self, 0x44) = 0.0f;
    U8(self, 0x48) = 0;
    FLT(self, 0x4C) = 0.0f;
    FLT(self, 0x50) = 0.0f;
    FLT(self, 0x54) = 0.0f;
    FLT(self, 0x58) = 0.0f;
    FLT(self, 0x5C) = 0.0f;
    FLT(self, 0x60) = 0.0f;
    FLT(self, 0x64) = 1.0f;
    FLT(self, 0x68) = 0.0f;
    FLT(self, 0x6C) = 0.0f;
    FLT(self, 0x70) = 0.0f;
    FLT(self, 0x74) = 0.0f;
    FLT(self, 0x78) = 1.0f;
    FLT(self, 0x7C) = 0.0f;
    FLT(self, 0x80) = 0.0f;
    FLT(self, 0x84) = 0.0f;
    U32(self, 0x8C) = 0;
    U32(self, 0x90) = 0;
    FLT(self, 0x94) = 0.0f;
    U8(self, 0x98) = 0;
    U8(self, 0x99) = 0;
    U8(self, 0x9A) = 0;
    U8(self, 0x9B) = 0;
    U8(self, 0x9C) = 0;
    U8(self, 0x9D) = 0;
    U32(self, 0xA0) = 0;
    FLT(self, 0xA4) = 0.0f;
    U8(self, 0xA8) = 0;
    FLT(self, 0xAC) = 0.0f;
    U8(self, 0xB0) = 0;
    U8(self, 0xB1) = 0;
    U8(self, 0xB2) = 0;
    U8(self, 0xB3) = 0;
    U8(self, 0xB4) = 0;
    U32(self, 0xB8) = 0;
    FLT(self, 0xBC) = 0.0f;
    U8(self, 0xC0) = 0;
    U32(self, 0xC4) = 0;
    U32(self, 0xC8) = 0;
    U32(self, 0xCC) = 0;
    U32(self, 0xD0) = 0;
    U32(self, 0xD4) = 0;
    U32(self, 0xD8) = 0;
    U32(self, 0xDC) = 0;
    FLT(self, 0xC) = 2500.0f;
    FLT(self, 0x10) = 2500.0f;
    FLT(self, 0x14) = 2500.0f;
    void* helper = V1C(owner, 0x2C);
    if (helper != 0) {
        helper = fn_1_C1ED8(helper, owner);
    }
    PTR(self, 0x88) = helper;
    return self;
}
