// REL unit .text 0x573D4..0x5744C: takes up to `count` items away from the
// player (+0xB0), reports them and mirrors the rest into the kart (+0x430).
//
// Names are local placeholders: only offsets, constants and call targets are
// verified from retail.

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

extern "C" void* lbl_1_bss_36DB4;
extern "C" void fn_1_D9B5C(void* mgr, void* player, s32 count);

extern "C" void fn_1_573D4(char* self, s32 count) {
    s32 n = *(s32*)(self + 0xB0);
    if (count < n) {
        n = count;
    }
    if (n != 0) {
        fn_1_D9B5C(lbl_1_bss_36DB4, self, n);
        *(s32*)(self + 0xB0) -= n;
        *(s32*)(*(char**)(self + 0x78) + 0x430) = *(s32*)(self + 0xB0);
    }
}
