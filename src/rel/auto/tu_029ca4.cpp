// main_rel unit .text 0x29CA4-0x29CB8
// Returns whether the u32 at +0x0C equals the argument.

typedef unsigned long u32;
typedef signed long s32;

extern "C" s32 fn_1_29CA4(char* self, u32 v) {
    return *(u32*)(self + 0xc) == v;
}
