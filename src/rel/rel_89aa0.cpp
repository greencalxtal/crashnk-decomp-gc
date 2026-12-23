// REL unit .text 0x89AA0..0x89AF4 (fn_1_89AA0): table entry at slot-2 from one
// of three tables (kind 0/1/2 -> +0xc/+0x10/+0x14), 0 for any other kind.
typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define VCALL(T, obj, off) (*(T*)((char*)*(void**)(obj) + (off)))

extern "C" s32 fn_1_89AA0(char* self, s32 slot, s32 kind) {
    s32 off;
    if (kind == 0) off = 0xc;
    else if (kind == 1) off = 0x10;
    else if (kind == 2) off = 0x14;
    else return 0;
    return *(s32*)(*(char**)(self + off) + (slot - 2) * 4);
}
