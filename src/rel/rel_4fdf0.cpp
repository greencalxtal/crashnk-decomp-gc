// main_rel unit .text 0x4FDF0-0x4FE5C
//
// fn_1_4FDF0: appends one bit to a bit writer (LSB-first). The bit is the
// flag byte at self+0x0C. Does nothing when the writer is full.

typedef unsigned char u8;
typedef unsigned int u32;

struct Flagged {
    u8 pad00[0x0C];
    u8 flag;  // 0x0C
};

struct BitOut {
    u8 pad00[4];
    u8* buf;     // 0x04
    u32 limit;   // 0x08
    u8 pad0C[4];
    u32 pos;     // 0x10, bit cursor
};

extern "C" void fn_1_4FDF0(Flagged* self, BitOut* out) {
    u32 pos = out->pos;
    if (pos + 1 > out->limit) {
        return;
    }
    out->pos = pos + 1;
    u8 bit = (u8)(1u << (pos & 7));
    if (self->flag) {
        out->buf[pos >> 3] |= bit;
    } else {
        out->buf[pos >> 3] &= (u8)~bit;
    }
}
