// REL unit .text 0x57348..0x5739C: sets the item count at +0xB0, limited to
// [0, game->0x64], and mirrors it into the kart (+0x430).
//
// Names are local placeholders: only offsets, constants and call targets are
// verified from retail.

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))

extern "C" char* lbl_1_bss_27C0;

extern "C" void fn_1_57348(char* self, s32 count) {
    s32 limit = *(s32*)(lbl_1_bss_27C0 + 0x64);
    *(s32*)(self + 0xB0) = MAX(MIN(count, limit), 0);
    *(s32*)(*(char**)(self + 0x78) + 0x430) = *(s32*)(self + 0xB0);
}
