// main_rel unit .text 0x3A5B0-0x3A970
// Network setup: serialises the game name (+0x20) and the player list (+0xF4) into a bit stream.

typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef unsigned long u32;

struct BitWriter {
    u8 pad0[4];
    u8* data;        // 0x04
    u32 capacity;    // 0x08, in bits
    u32 pad0c;       // 0x0C
    u32 writePos;    // 0x10, in bits
};

struct Player {
    u32 f0;          // 0x00 (6-bit field)
    u32 f4;          // 0x04 (3-bit field)
    char name[0x10]; // 0x08
};

struct Setup {
    u8 pad0[0x20];
    char name[0xD4]; // 0x20
    Player players[4]; // 0xF4
    s32 count;       // 0x154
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

extern "C" {
extern Setup* lbl_1_bss_B834;
void fn_1_5880(BitWriter* s, const char* str);
}

extern "C" void fn_1_3A5B0(void* unused, BitWriter* w) {
    Setup* s = lbl_1_bss_B834;
    fn_1_5880(w, s->name);
    writeBits(w, s->count, 3);
    for (s32 i = 0; i < s->count; i++) {
        Player* p = &s->players[i];
        writeBits(w, p->f0, 6);
        writeBits(w, p->f4, 3);
        fn_1_5880(w, p->name);
    }
}
