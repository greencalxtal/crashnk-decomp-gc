// REL unit .text 0x59D58..0x59D80 (hot census function).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): one predicate.
// fn_1_59D58 returns 1 when the byte at +0xC is in [0x16, 0x1B), else 0.

typedef unsigned char u8;
typedef signed int s32;

extern "C" s32 fn_1_59D58(void* self) {
    u8 v = *(u8*)((u8*)self + 0xC);
    if (v < 0x1B) {
        if (v < 0x16) {
            return 0;
        }
        return 1;
    }
    return 0;
}
