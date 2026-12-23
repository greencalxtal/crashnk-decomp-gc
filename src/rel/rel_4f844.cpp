// main_rel unit .text 0x4F844-0x4FD30
//
// fn_1_4F844: reads from a bit stream (LSB-first within each byte): a 2-bit
// index, a 32-bit value, another 32-bit value and one flag bit. Each read is
// skipped (value 0) when it would run past the stream end. The index selects
// a 0x14-byte record in lbl_12C5C; the record's +0x1C/+0x20 and +0x24/+0x28
// words are updated when they change. When +0x1C changes and the flag is set,
// fn_1_1031B8 is called on the global audio manager.
//
// The retail code uses a byte-copy helper, a byte swap and a fast path for
// byte-aligned 32-bit reads. The per-bit loop below gives the same values.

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

extern "C" {
extern void* lbl_1_bss_12C5C;
extern void* lbl_1_bss_43CDC;
extern char lbl_1_data_ABC0[];
extern const float lbl_1_rodata_145A0;
extern const float lbl_1_rodata_1458C;
s32 fn_1_1031B8(void* mgr, char* name, void* pos, s32 a, s32 b, float f1, float f2);
}

static u32 bitAt(const BitIn* in, u32 bit) {
    return (in->buf[bit >> 3] >> (bit & 7)) & 1;
}

static u32 readBits(BitIn* in, u32 n) {
    u32 v = 0;
    for (u32 i = 0; i < n; i++) {
        v |= bitAt(in, in->pos + i) << i;
    }
    in->pos += n;
    return v;
}

extern "C" void fn_1_4F844(void* unused, BitIn* in) {
    u32 v1 = 0;
    u32 v2 = 0;
    u32 v3 = 0;
    u32 v4 = 0;

    if (in->pos + 2 <= in->end) {
        v1 = readBits(in, 2);
    }
    if (in->pos + 32 <= in->end) {
        v2 = readBits(in, 32);
    }
    if (in->pos + 32 <= in->end) {
        v3 = readBits(in, 32);
    }
    if (in->pos + 1 <= in->end) {
        v4 = bitAt(in, in->pos);
        in->pos += 1;
    }

    // v1 is 0..3, so the record index stays inside lbl_12C5C's table.
    u8* rec = (u8*)lbl_1_bss_12C5C + v1 * 0x14;
    if (*(u32*)(rec + 0x1C) != v2) {
        *(u32*)(rec + 0x1C) = v2;
        *(u32*)(rec + 0x20) = 0;
        if (v4 & 0xff) {
            fn_1_1031B8(lbl_1_bss_43CDC, lbl_1_data_ABC0, 0, 0, 0,
                        lbl_1_rodata_145A0, lbl_1_rodata_1458C);
        }
    }

    rec = (u8*)lbl_1_bss_12C5C + v1 * 0x14;
    if (*(u32*)(rec + 0x24) != v3) {
        *(u32*)(rec + 0x24) = v3;
        *(u32*)(rec + 0x28) = 0;
    }
}
