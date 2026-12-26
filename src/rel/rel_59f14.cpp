// REL unit .text 0x59F14..0x59F38 (hot census function).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): one tail-forwarder.
// fn_1_59F14 loads the word at +0x3C and calls fn_1_6C4B4 with it.

typedef unsigned char u8;
typedef signed int s32;

extern "C" void* fn_1_6C4B4(s32);

extern "C" void* fn_1_59F14(void* self) {
    return fn_1_6C4B4(*(s32*)((u8*)self + 0x3C));
}
