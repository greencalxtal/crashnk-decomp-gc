// main_rel unit .text 0x8AB2C-0x8AB8C
// Object init: owner at +0, vtable at +4, zeroes, -1 words at +0xC4/+0xC8,
// clears the flag bytes via fn_1_8ABE0. Returns self.
typedef unsigned char u8;
typedef signed int s32;
#define FLD(p, off, T) (*(T*)((u8*)(p) + (off)))

extern "C" {
extern char lbl_1_data_F824[];
void fn_1_8ABE0(void* self);
}

extern "C" void* fn_1_8AB2C(void* obj, void* owner) {
    FLD(obj, 0x0, void*) = owner;
    FLD(obj, 0x4, void*) = lbl_1_data_F824;
    FLD(obj, 0x8, u8) = 0;
    FLD(obj, 0x9, u8) = 0;
    FLD(obj, 0xC, s32) = 0;
    FLD(obj, 0xC4, s32) = -1;
    FLD(obj, 0xC8, s32) = -1;
    FLD(obj, 0xCC, s32) = 0;
    fn_1_8ABE0(obj);
    return obj;
}
