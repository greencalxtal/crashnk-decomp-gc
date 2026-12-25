// main_rel unit .text 0x4F518-0x4F684
//
// fn_1_4F518: reads a 3-bit field from a bit stream (LSB-first within each
// byte), advances the cursor, adds field * 1000 to the total at
// lbl_84C0->+0x10->+0x40, then calls fn_1_F3DB8 with the field value.
// The retail code copies the bits into a zeroed word and byte-swaps it,
// which is the same as the per-bit loop below.

typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;

struct BitIn {
    u8 pad00[4];
    u8* buf;   // 0x04
    u8 pad08[4];
    u32 pos;   // 0x0C, bit cursor
    u32 end;   // 0x10, bit limit
};

struct Acc {
    u8 pad00[0x40];
    s32 total;  // 0x40
};

struct Root {
    u8 pad00[0x10];
    Acc* acc;  // 0x10
};

extern "C" {
extern Root* lbl_1_bss_84C0;
s32 fn_1_F3DB8(s32 v);
}

static u32 bitAt(const BitIn* in, u32 bit) {
    return (in->buf[bit >> 3] >> (bit & 7)) & 1;
}

extern "C" s32 fn_1_4F518(void* unused, BitIn* in) {
    s32 v;
    if (in->pos + 3 > in->end) {
        v = 0;
    } else {
        u32 field = 0;
        for (u32 i = 0; i < 3; i++) {
            field |= bitAt(in, in->pos + i) << i;
        }
        in->pos += 3;
        v = (s32)field;
    }
    lbl_1_bss_84C0->acc->total += v * 1000;
    return fn_1_F3DB8(v);
}
