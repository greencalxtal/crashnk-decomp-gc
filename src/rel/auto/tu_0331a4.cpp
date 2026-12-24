// main_rel unit .text 0x331A4-0x34100
//
// fn_1_331A4: serialises the owner record (arg 1) into the bit stream (arg 2).
// Each field is written only when it fits (pos + nbits <= capacity); a field
// that does not fit is skipped and the position stays. Writes take the low
// nbits of the value, LSB first, into the byte buffer. Retail inlines this
// writer many times (it byte-swaps the value onto the stack and copies it out
// bit by bit); putBits below is the same result without the byte-order tricks.
// fn_1_94C48, fn_1_AEA30 and fn_1_AA38 are called unconditionally (as in retail).
//
// Field names are placeholders: only offsets and call targets are verified.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Stream {
    u8 pad0[4];
    u8* data;       // 0x04
    u32 cap;        // 0x08, capacity in bits
    u8 padC[4];
    u32 bit;        // 0x10, write position in bits
};

struct Sub {
    u8 pad000[0x78];
    void* f78;      // 0x78
    u8* f7C;        // 0x7C, record with a flag byte at +0x49
    void* f80;      // 0x80
    u8 pad84[0x2C];
    u32 fB0;        // 0xB0
    u8 padB4[0x18];
    u32 fCC;        // 0xCC
    u8 padD0[0x10];
    s32 fE0;        // 0xE0
    u8 padE4[4];
    s32 fE8;        // 0xE8
    u8 padEC[0x40];
    u32 f12C;       // 0x12C
    u32 f130;       // 0x130
    u32 f134;       // 0x134
    u8 f138;        // 0x138 flag
    u8 f139;        // 0x139 flag
    u8 f13A;        // 0x13A flag
    u8 f13B;        // 0x13B flag, selects the 0x13C field
    u32 f13C;       // 0x13C
};

struct Owner {
    u8 pad00[0x10];
    Sub* sub;       // 0x10
    u32 f14;        // 0x14
    u32 f18;        // 0x18
};

struct Global36 {
    u8 pad00[0x18];
    u32 f18;        // 0x18
};

extern "C" {
extern void* lbl_1_bss_967C;
extern void* lbl_1_bss_36DB4;
void fn_1_94C48(void* self, void* bs);
void fn_1_AEA30(void* self, void* bs);
void fn_1_AA38(void* bs, u32 value, s32 bits);
u32 fn_1_2D870(void* mgr, u32 id);
}

// Writes the low n bits of v at the stream position if they fit.
static void putBits(Stream* bs, u32 v, u32 n) {
    u32 pos = bs->bit;
    if (pos + n > bs->cap) {
        return;
    }
    for (u32 i = 0; i < n; i++) {
        u32 p = pos + i;
        u8 m = (u8)(1 << (p & 7));
        if ((v >> i) & 1) {
            bs->data[p >> 3] |= m;
        } else {
            bs->data[p >> 3] &= (u8)~m;
        }
    }
    bs->bit = pos + n;
}

extern "C" void fn_1_331A4(Owner* self, Stream* bs) {
    Sub* p = self->sub;

    putBits(bs, self->f14, 8);
    putBits(bs, fn_1_2D870(lbl_1_bss_967C, self->f18), 8);
    fn_1_94C48(p->f78, bs);
    fn_1_AEA30(p->f80, bs);
    putBits(bs, p->fB0, 8);
    putBits(bs, p->fCC, 16);
    putBits(bs, ((Global36*)lbl_1_bss_36DB4)->f18, 8);
    fn_1_AA38(bs, p->fE0, 8);
    fn_1_AA38(bs, p->fE8, 8);
    putBits(bs, p->f12C, 8);
    putBits(bs, p->f7C[0x49] != 0, 1);
    putBits(bs, p->f130, 6);
    putBits(bs, p->f134, 6);
    putBits(bs, ((Global36*)lbl_1_bss_36DB4)->f18, 6);
    putBits(bs, p->f138 != 0, 1);
    putBits(bs, p->f139 != 0, 1);
    putBits(bs, p->f13A != 0, 1);
    if (p->f13B != 0) {
        putBits(bs, 1, 1);
        putBits(bs, p->f13C, 8);
    } else {
        putBits(bs, 0, 1);
    }
}
