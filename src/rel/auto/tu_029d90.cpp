// main_rel unit .text 0x29D90-0x2A154
// Reads a 4-bit entry count, then per entry: a 16-byte string, a 6-bit and a 3-bit field,
// and hands each entry to fn_1_392F0 on lbl_1_bss_B834. Clears its +0xF0 word first.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct BitReader {
    u8 pad0[4];
    const u8* data;  // 0x04
    u32 pad8;        // 0x08
    u32 bit;         // 0x0C cursor, in bits
    u32 len;         // 0x10 total bits
};

extern void* lbl_1_bss_B834;

extern "C" {
void fn_1_635C(BitReader* r, char* dst, u32 maxLen);
void fn_1_392F0(void* scene, s32 i, u32 a, u32 b, void* buf);
}

// Reads n bits LSB-first; fails (returns 0, cursor unchanged) when fewer than n are left.
static u32 readBits(BitReader* r, u32 n) {
    if (r->bit + n > r->len)
        return 0;
    u32 v = 0;
    for (u32 i = 0; i < n; i++) {
        u32 p = r->bit + i;
        v |= (u32)((r->data[p >> 3] >> (p & 7)) & 1) << i;
    }
    r->bit += n;
    return v;
}

extern "C" void fn_1_29D90(void* unused, BitReader* r) {
    u8* scene = (u8*)lbl_1_bss_B834;
    *(u32*)(scene + 0xf0) = 0;
    s32 count = (s32)readBits(r, 4);
    for (s32 i = 0; i < count; i++) {
        char buf[16];
        fn_1_635C(r, buf, 0x10);
        u32 v6 = readBits(r, 6);
        u32 v3 = readBits(r, 3);
        fn_1_392F0(scene, i, v6, v3, buf);
    }
}
