// main_rel unit .text 0x2A2E4-0x2A6BC
// Writer counterpart of the manager dump: a 4-bit total from fn_1_275A0, then for each of the
// eight groups and each entry a string (fn_1_5880), a 6-bit field (+0x14) and a 3-bit field (+0x10).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct BitWriter {
    u8 pad0[4];
    u8* data;        // 0x04
    u32 capacity;    // 0x08, in bits
    u32 pad0c;       // 0x0C
    u32 writePos;    // 0x10, in bits
};

struct Entry {
    u8 pad00[0x10];
    u32 f10;         // 0x10 (3-bit field)
    u32 f14;         // 0x14 (6-bit field)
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
extern void* lbl_1_bss_8904;
s32 fn_1_275A0(void* mgr);
s32 fn_1_27548(char* self, s32 idx);
void* fn_1_2756C(void* obj, s32 idx, s32 k);
void fn_1_5880(BitWriter* s, const char* str);
}

extern "C" void fn_1_2A2E4(void* unused, BitWriter* w) {
    void* mgr = lbl_1_bss_8904;
    s32 total = fn_1_275A0(mgr);
    writeBits(w, (u32)total, 4);
    for (s32 k = 0; k < 8; k++) {
        for (s32 j = 0; j < fn_1_27548((char*)mgr, k); j++) {
            Entry* e = (Entry*)fn_1_2756C(mgr, k, j);
            fn_1_5880(w, (const char*)e);
            writeBits(w, e->f14, 6);
            writeBits(w, e->f10, 3);
        }
    }
}
