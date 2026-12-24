// main_rel unit .text 0x29838-0x2998C
// Reads a 4-bit value from the reader (0 when fewer than 4 bits are left), stores it
// in lbl_1_bss_B834->+0x168 and sets lbl_1_bss_FA7C to 2.

typedef unsigned char u8;
typedef unsigned long u32;

struct BitReader {
    u8 pad0[4];
    const u8* data;  // 0x04
    u32 pad8;        // 0x08
    u32 bit;         // 0x0C cursor, in bits
    u32 len;         // 0x10 total bits
};

extern void* lbl_1_bss_B834;
extern u32 lbl_1_bss_FA7C;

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

extern "C" void fn_1_29838(void* unused, BitReader* r) {
    u32 v = readBits(r, 4);
    *(u32*)((u8*)lbl_1_bss_B834 + 0x168) = v;
    lbl_1_bss_FA7C = 2;
}
