// main_rel unit .text 0x29B1C-0x29C48
// Writes the low 4 bits of the record's +0x10 word into the writer (nothing when the
// writer has fewer than 4 bits left).

typedef unsigned char u8;
typedef unsigned long u32;

struct BitWriter {
    u8 pad0[4];
    u8* data;        // 0x04
    u32 capacity;    // 0x08, in bits
    u32 pad0c;       // 0x0C
    u32 writePos;    // 0x10, in bits
};

struct Rec {
    void* allocator;  // 0x00
    void* vtable;     // 0x04
    u8 b08;           // 0x08
    u8 pad09[3];
    u32 w0c;          // 0x0C
    u32 idx;          // 0x10
};

// Writes the low n bits of v LSB-first; skipped when fewer than n bits are left.
static void writeBits(BitWriter* w, u32 v, u32 n) {
    if (w->writePos + n > w->capacity)
        return;
    for (u32 i = 0; i < n; i++) {
        u32 p = w->writePos + i;
        u8 m = (u8)(1u << (p & 7));
        if ((v >> i) & 1)
            w->data[p >> 3] |= m;
        else
            w->data[p >> 3] &= (u8)~m;
    }
    w->writePos += n;
}

extern "C" void fn_1_29B1C(Rec* self, BitWriter* w) {
    writeBits(w, self->idx, 4);
}
