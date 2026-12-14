// REL unit .text 0x287BB4..0x287E90 region: flag
// byte at +0x18 (bits 0x80/0x40/0x20) accessors and
// ctor/deleting-dtor. fn_1_287BB4 stamps
// lbl_1_data_36454, float from lbl_1_rodata_1ACF8 at
// +0x14, flag word +0x18 = (w & ~0x80000000) |
// 0x40000000 & ~0x20000000, zeroes +0x1C/+0x24/+0x28.
// fn_1_287C34 sets bit 0x40 from arg1 when arg1 is
// nonzero or bit 0x80 is clear, then conditionally
// calls
// fn_1_288638(obj) and fn_1_2AB8CC(obj,arg0,arg1).
// fn_1_287CB8 inc/dec the +0x1C counter (clamped at
// 0) with a slot-0x1C(1,1) notification.
// fn_1_287D60 sets bit 0x20 from arg1 and notifies
// slot 0x1C(arg1==0,1).
// fn_1_287DAC is the deleting dtor (vt chain,
// fn_1_2A6B1C(arg0,1), fn_1_2321F8(arg0+8,0)).
// fn_1_287E6C sets bit 0x80 and clears 0x40.

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_36454[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_1ACF8;

typedef void (*Slot1CFn)(void* self, s32 a, s32 b);

extern "C" {
void* fn_1_287BB4(void* arg0);
void fn_1_287C34(void* arg0, u8 arg1, u8 arg2);
void fn_1_287CB8(void* arg0, u8 arg1);
void fn_1_287D60(void* arg0, s8 arg1);
void* fn_1_287DAC(void* arg0, s16 arg1);
void fn_1_287E6C(void* arg0);

void fn_1_2349E8(void* self);
void* fn_1_288638(void* p);
void fn_1_2AB8CC(void* obj, void* spare, u8 mode);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* ptr, s32 size, s32 align);
}

extern "C" void* fn_1_287BB4(void* arg0_) {
    char* arg0 = (char*)arg0_;
    fn_1_2349E8(arg0_);
    *(void**)arg0 = lbl_1_data_36454;
    *(f32*)(arg0 + 0x14) = lbl_1_rodata_1ACF8;
    *(s32*)(arg0 + 0x18) = *(s32*)(arg0 + 0x18) & ~0x80000000;
    *(s32*)(arg0 + 0x18) = *(s32*)(arg0 + 0x18) | 0x40000000;
    *(s32*)(arg0 + 0x18) = *(s32*)(arg0 + 0x18) & ~0x20000000;
    *(s32*)(arg0 + 0x1C) = 0;
    *(s32*)(arg0 + 0x24) = 0;
    *(s32*)(arg0 + 0x28) = 0;
    return arg0_;
}

extern "C" void fn_1_287C34(void* arg0_, u8 arg1, u8 arg2) {
    char* arg0 = (char*)arg0_;
    u8 byte = *(u8*)(arg0 + 0x18);
    if (arg1 == 0 || (byte & 0x80) == 0) {
        byte = (u8)((byte & ~0x40) | ((arg1 & 1) << 6));
        *(u8*)(arg0 + 0x18) = byte;
        if (*(void**)(arg0 + 0x24) != 0 && arg2 != 0) {
            fn_1_288638(*(void**)(arg0 + 0x24));
            fn_1_2AB8CC(*(void**)(arg0 + 0x24), arg0_, arg1);
        }
    }
}

extern "C" void fn_1_287CB8(void* arg0_, u8 arg1) {
    char* arg0 = (char*)arg0_;
    u8 byte = *(u8*)(arg0 + 0x18);
    if ((byte & 0x80) != 0 || (byte & 0x20) != 0) {
        return;
    }
    if (arg1 != 0) {
        *(s32*)(arg0 + 0x1C) = *(s32*)(arg0 + 0x1C) + 1;
        if ((*(u8*)(arg0 + 0x18) & 0x40) == 0) {
            ((Slot1CFn*)(*(char**)arg0_))[7](arg0_, 1, 1);
        }
    } else {
        *(s32*)(arg0 + 0x1C) = *(s32*)(arg0 + 0x1C) - 1;
        if (*(s32*)(arg0 + 0x1C) < 0) {
            *(s32*)(arg0 + 0x1C) = 0;
        }
    }
}

extern "C" void fn_1_287D60(void* arg0_, s8 arg1) {
    char* arg0 = (char*)arg0_;
    u8 byte = *(u8*)(arg0 + 0x18);
    byte = (u8)((byte & ~0x20) | ((arg1 & 1) << 5));
    *(u8*)(arg0 + 0x18) = byte;
    ((Slot1CFn*)(*(char**)arg0_))[7](arg0_, arg1 == 0, 1);
}

extern "C" void* fn_1_287DAC(void* arg0, s16 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = lbl_1_data_36454;
        *(void**)arg0 = lbl_1_data_33EC4;
        *(void**)arg0 = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0, 1);
        fn_1_2321F8((char*)arg0 + 8, 0);
        *(void**)arg0 = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0, *(s32*)((char*)arg0 + 4), 7);
        }
    }
    return arg0;
}

extern "C" void fn_1_287E6C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(u8*)(arg0 + 0x18) = *(u8*)(arg0 + 0x18) | 0x80;
    *(u8*)(arg0 + 0x18) = *(u8*)(arg0 + 0x18) & ~0x40;
}
