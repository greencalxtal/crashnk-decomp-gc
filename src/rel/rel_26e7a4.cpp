// REL unit .text 0x26E7A4..0x26E918 (Havok physics, cold census):
// fn_1_26E7A4 fills a 0x80-byte contact record from a pair of bodies and a
// 0x60-byte contact struct (4x4 matrix, flag byte, five floats, two ints);
// fn_1_26E8AC frees a {buffer, count, cap|flag} array and optionally the object.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): the field copies are exact;
// mwcc schedules the float loads/stores in a different order.

typedef unsigned char u8;
typedef short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

template <typename T> static inline T& A(void* p, u32 off) { return *(T*)((u8*)p + off); }

extern "C" {
void fn_1_236F64(void* object, void* field, s32 flags);
void fn_80006E00(void* p);
}

extern char lbl_1_data_3CF0;
extern char lbl_1_data_3D14;

extern "C" void fn_1_26E7A4(void* self, void* pair, void* info) {
    // the 3CF0 store is overwritten by 3D14 in retail; both kept for the same stores
    A<void*>(self, 0x00) = &lbl_1_data_3CF0;
    A<void*>(self, 0x00) = &lbl_1_data_3D14;
    A<u32>(self, 0x08) = 0;
    A<u32>(self, 0x0C) = 0;
    A<u8>(self, 0x50) = 0;
    A<s32>(self, 0x68) = -1;
    A<s32>(self, 0x6C) = -1;
    A<u32>(self, 0x08) = A<u32>(pair, 0x0);
    A<u32>(self, 0x0C) = A<u32>(pair, 0x4);
    A<f32>(self, 0x10) = A<f32>(info, 0x00);
    A<f32>(self, 0x14) = A<f32>(info, 0x04);
    A<f32>(self, 0x18) = A<f32>(info, 0x08);
    A<f32>(self, 0x1C) = A<f32>(info, 0x0C);
    A<f32>(self, 0x20) = A<f32>(info, 0x10);
    A<f32>(self, 0x24) = A<f32>(info, 0x14);
    A<f32>(self, 0x28) = A<f32>(info, 0x18);
    A<f32>(self, 0x2C) = A<f32>(info, 0x1C);
    A<f32>(self, 0x30) = A<f32>(info, 0x20);
    A<f32>(self, 0x34) = A<f32>(info, 0x24);
    A<f32>(self, 0x38) = A<f32>(info, 0x28);
    A<f32>(self, 0x3C) = A<f32>(info, 0x2C);
    A<f32>(self, 0x40) = A<f32>(info, 0x30);
    A<f32>(self, 0x44) = A<f32>(info, 0x34);
    A<f32>(self, 0x48) = A<f32>(info, 0x38);
    A<f32>(self, 0x4C) = A<f32>(info, 0x3C);
    A<u8>(self, 0x50) = A<u8>(info, 0x40);
    A<f32>(self, 0x54) = A<f32>(info, 0x44);
    A<f32>(self, 0x58) = A<f32>(info, 0x48);
    A<f32>(self, 0x5C) = A<f32>(info, 0x4C);
    A<f32>(self, 0x60) = A<f32>(info, 0x50);
    A<f32>(self, 0x64) = A<f32>(info, 0x54);
    A<s32>(self, 0x68) = A<s32>(info, 0x58);
    A<s32>(self, 0x6C) = A<s32>(info, 0x5C);
}

extern "C" void* fn_1_26E8AC(void* self, s16 flags) {
    if (self != 0) {
        u32 cap = A<u32>(self, 0x8);
        if (!(cap & 0x80000000u)) {
            fn_1_236F64(A<void*>(self, 0x0), (void*)(cap << 3), 4);
        }
        if (flags > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
