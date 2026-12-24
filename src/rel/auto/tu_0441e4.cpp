// main_rel unit .text 0x441E4-0x44FA8 (from tu_0441e4)
//
// Front-end menu state. data 5BA8 is the option table: each option is a
// string-compare key at +off (fn_1_4C084 + fn_8003D81C), gated by fn_1_4B5BC.
// bss E4E8 holds per-slot tables: +0x4EC (values from fn_1_44FA8), +0x4FC
// (fn_1_4522C / fn_1_2D3A8 results), +0x50C (counters from fn_1_1A1FD8).
// bss E9C4/E9C8 hold the (group, item) pair that fn_1_44488 selects.
// bss E9F4 is a 4-byte-stride pointer table indexed by slot.

typedef signed long s32;
typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);
s32 fn_1_1A1FD8();
void fn_1_1B1A94(u32 mask);
s32 fn_1_2D3A8(s32 v);
void fn_1_39238(void* self, s32 a, s32 b, s32 c, const char* name);
s32 fn_1_44FA8(const char* s);
s32 fn_1_4522C(const char* s);
void fn_1_48B60(void* p);
s32 fn_1_4B37C(void* a, s32 b);
void* fn_1_4B4AC(void* a, s32 b);
u8 fn_1_4B5BC(void* a, s32 b);
void fn_1_4BC60(void* a, s32 b);
void* fn_1_4C084(void* msg);
s32 fn_8003D81C(void* a, void* b);

extern char lbl_1_data_5BA8[];
extern char lbl_1_bss_E4E8[];
extern void* lbl_1_bss_950;
extern void* lbl_1_bss_B834;
extern s32 lbl_1_bss_E9C4;
extern s32 lbl_1_bss_E9C8;
extern void* lbl_1_bss_E9F4[];
}

#define W32(base, off) (*(s32*)((char*)(base) + (off)))

// True when the key at data+off compares equal to x (fn_8003D81C returns 0).
static bool keyMatch(void* x, char* d, s32 off) {
    return fn_8003D81C(x, fn_1_4C084(d + off)) == 0;
}

extern "C" void fn_1_441E4(s32 idx, void* val) {
    fn_1_48B60(val);
    lbl_1_bss_E9F4[idx] = val;
}

extern "C" s32 fn_1_44230(void) {
    char* D = lbl_1_data_5BA8;
    char* S = lbl_1_bss_E4E8;
    char b20[16];
    char b14[16];
    char b8[16];

    s32 n = fn_1_4B37C(D + 0x1B8, 0);
    bool notOne = (n != 1);
    if (!notOne) {
        W32(S, 0x50C) = 0;
    }

    // Per slot: format the counter (+1) and resolve the name string.
    s32 i = 0;
    s32 off = 0;
    for (; i < n; ++i, off += 4) {
        fn_1_13A2DC(b20, 10, D + 0x1C4, W32(S, 0x50C + off) + 1);
        const char* str = (W32(S, 0x50C + off) != 0) ? b20 : D + 0x1D0;
        W32(S, 0x4EC + off) = fn_1_44FA8(str);
    }

    if (fn_1_4B5BC(D + 0x158, 0) != 0 && ((u8*)lbl_1_bss_950)[0x369] == 0) {
        if (!notOne) {
            W32(S, 0x4FC) = fn_1_2D3A8(W32(S, 0x4EC));
        } else if (n == 2 && fn_1_4B5BC(D + 0x1DC, 0) != 0) {
            s32 o = i * 4; // i == n == 2 here
            fn_1_13A2DC(b14, 10, D + 0x1E8, W32(S, 0x50C + o) + 1);
            const char* s = (W32(S, 0x50C + o) != 0) ? b14 : D + 0x1F4;
            s32 r = fn_1_4522C(s);
            W32(S, 0x4FC) = r;
            W32(S, 0x500) = r;
        } else {
            for (s32 j = 0, k = 0; j < n; ++j, k += 4) {
                fn_1_13A2DC(b8, 10, D + 0x1E8, W32(S, 0x50C + k) + 1);
                const char* s = (W32(S, 0x50C + k) != 0) ? b8 : D + 0x1F4;
                W32(S, 0x4FC + k) = fn_1_4522C(s);
            }
        }
    } else {
        for (s32 k = 0; k < n; ++k) {
            W32(S, 0x4FC + k * 4) = 0;
        }
    }

    if (!notOne) {
        W32(S, 0x50C) = fn_1_1A1FD8();
    }

    off = 0;
    for (s32 k = 0; k < n; ++k, off += 4) {
        fn_1_39238(lbl_1_bss_B834, W32(S, 0x50C + off), W32(S, 0x4EC + off),
                   W32(S, 0x4FC + off), D + 0x200);
    }
    fn_1_1B1A94(0);
    return 0;
}

extern "C" void fn_1_44488(void* P, void* Q) {
    char* D = lbl_1_data_5BA8;
    lbl_1_bss_E9C4 = 2;
    lbl_1_bss_E9C8 = -1;
    void* h = fn_1_4B4AC(P, 0);
    if (keyMatch(h, D, 0x208)) {
        void* t = fn_1_4B4AC(Q, 0);
        if (keyMatch(t, D, 0x214)) {
            lbl_1_bss_E9C4 = 0; lbl_1_bss_E9C8 = 0;
        } else if (keyMatch(t, D, 0x21C)) {
            lbl_1_bss_E9C4 = 0; lbl_1_bss_E9C8 = 1;
        } else if (keyMatch(t, D, 0x228)) {
            lbl_1_bss_E9C4 = 0; lbl_1_bss_E9C8 = 2;
        } else if (keyMatch(t, D, 0x230)) {
            lbl_1_bss_E9C4 = 0; lbl_1_bss_E9C8 = 3;
        } else if (keyMatch(t, D, 0x238)) {
            lbl_1_bss_E9C4 = 0; lbl_1_bss_E9C8 = 4;
        } else if (keyMatch(t, D, 0x244)) {
            lbl_1_bss_E9C4 = 0; lbl_1_bss_E9C8 = 5;
        } else if (keyMatch(t, D, 0x250)) {
            lbl_1_bss_E9C4 = 0; lbl_1_bss_E9C8 = 6;
        }
    } else if (keyMatch(h, D, 0x25C)) {
        lbl_1_bss_E9C4 = 1;
        void* t = fn_1_4B4AC(Q, 0);
        if (keyMatch(t, D, 0x264)) {
            lbl_1_bss_E9C8 = 7;
        } else if (keyMatch(t, D, 0x26C)) {
            lbl_1_bss_E9C8 = 8;
        }
    } else if (keyMatch(h, D, 0x270)) {
        lbl_1_bss_E9C4 = 2;
        lbl_1_bss_E9C8 = 9;
        void* t = fn_1_4B4AC(Q, 0);
        if (keyMatch(t, D, 0x278)) {
            lbl_1_bss_E9C8 = 9;
        } else if (keyMatch(t, D, 0x280)) {
            lbl_1_bss_E9C8 = 0xA;
        }
    } else if (keyMatch(h, D, 0x284)) {
        lbl_1_bss_E9C4 = 3;
        lbl_1_bss_E9C8 = 9;
        void* t = fn_1_4B4AC(Q, 0);
        if (keyMatch(t, D, 0x278)) {
            lbl_1_bss_E9C8 = 9;
        } else if (keyMatch(t, D, 0x280)) {
            lbl_1_bss_E9C8 = 0xA;
        } else if (keyMatch(t, D, 0x288)) {
            lbl_1_bss_E9C8 = 0xB;
        }
    } else if (keyMatch(h, D, 0x298)) {
        lbl_1_bss_E9C4 = 4;
        lbl_1_bss_E9C8 = 0xC;
        void* t = fn_1_4B4AC(Q, 0);
        if (keyMatch(t, D, 0x2A0)) {
            lbl_1_bss_E9C8 = 0xC;
        } else if (keyMatch(t, D, 0x2B0)) {
            lbl_1_bss_E9C8 = 0xD;
        } else if (keyMatch(t, D, 0x2BC)) {
            lbl_1_bss_E9C8 = 0x11;
        } else if (keyMatch(t, D, 0x2C8)) {
            lbl_1_bss_E9C8 = 0xE;
        } else if (keyMatch(t, D, 0x2D4)) {
            lbl_1_bss_E9C8 = 0xF;
        } else if (keyMatch(t, D, 0x2E0)) {
            lbl_1_bss_E9C8 = 0x10;
        }
    } else if (keyMatch(h, D, 0x2EC)) {
        lbl_1_bss_E9C4 = 6;
        lbl_1_bss_E9C8 = -1;
    }
}

// Option-flag word from the 0x2FC gate and the 0x30C..0x3DC key table.
extern "C" s32 fn_1_44A1C(u8 arg0) {
    char* D = lbl_1_data_5BA8;
    if (arg0 == 0) {
        if (fn_1_4B5BC(D + 0x2FC, 0) == 0) {
            return -1;
        }
    }
    s32 r = 0;
    if (fn_1_4B5BC(D + 0x30C, 0) != 0) r |= 0x1000;
    if (fn_1_4B5BC(D + 0x31C, 0) != 0) r |= 0x10;
    if (fn_1_4B5BC(D + 0x328, 0) != 0) r |= 0x8;
    if (fn_1_4B5BC(D + 0x338, 0) != 0) r |= 0x2;
    if (fn_1_4B5BC(D + 0x344, 0) != 0) r |= 0x4;
    if (fn_1_4B5BC(D + 0x354, 0) != 0) r |= 0x2000;
    if (fn_1_4B5BC(D + 0x364, 0) != 0) r |= 0x20000;
    if (fn_1_4B5BC(D + 0x374, 0) != 0) r |= 0x10000;
    if (fn_1_4B5BC(D + 0x384, 0) != 0) r |= 0x8000;
    if (fn_1_4B5BC(D + 0x394, 0) != 0) r |= 0x40000;
    if (fn_1_4B5BC(D + 0x3A0, 0) != 0) r |= 0x80000;
    if (fn_1_4B5BC(D + 0x3B0, 0) != 0) r |= 0x200;
    if (fn_1_4B5BC(D + 0x3C0, 0) != 0) r |= 0x100;
    if (fn_1_4B5BC(D + 0x3CC, 0) != 0) r |= 0x80;
    if (fn_1_4B5BC(D + 0x3DC, 0) != 0) r |= 0x4000;
    return r;
}

// Inverse of fn_1_44A1C: writes each flag bit back to its key slot.
extern "C" void fn_1_44BE4(u32 mask) {
    char* D = lbl_1_data_5BA8;
    fn_1_4BC60(D + 0x30C, (mask >> 12) & 1);
    fn_1_4BC60(D + 0x31C, (mask >> 4) & 1);
    fn_1_4BC60(D + 0x328, (mask >> 3) & 1);
    fn_1_4BC60(D + 0x338, (mask >> 1) & 1);
    fn_1_4BC60(D + 0x344, (mask >> 2) & 1);
    fn_1_4BC60(D + 0x354, (mask >> 13) & 1);
    fn_1_4BC60(D + 0x364, (mask >> 17) & 1);
    fn_1_4BC60(D + 0x374, (mask >> 16) & 1);
    fn_1_4BC60(D + 0x384, (mask >> 15) & 1);
    fn_1_4BC60(D + 0x394, (mask >> 18) & 1);
    fn_1_4BC60(D + 0x3A0, (mask >> 19) & 1);
    fn_1_4BC60(D + 0x3B0, (mask >> 9) & 1);
    fn_1_4BC60(D + 0x3C0, (mask >> 8) & 1);
    fn_1_4BC60(D + 0x3CC, (mask >> 7) & 1);
    fn_1_4BC60(D + 0x3DC, (mask >> 14) & 1);
}

// Second option-flag word, same shape as fn_1_44A1C over the 0x3EC..0x4C4 keys.
extern "C" s32 fn_1_44CD0(u8 arg0) {
    char* D = lbl_1_data_5BA8;
    if (arg0 == 0) {
        if (fn_1_4B5BC(D + 0x2FC, 0) == 0) {
            return -1;
        }
    }
    s32 r = 0;
    if (fn_1_4B5BC(D + 0x3EC, 0) != 0) r |= 0x1000;
    if (fn_1_4B5BC(D + 0x3F8, 0) != 0) r |= 0x10;
    if (fn_1_4B5BC(D + 0x404, 0) != 0) r |= 0x8;
    if (fn_1_4B5BC(D + 0x414, 0) != 0) r |= 0x2;
    if (fn_1_4B5BC(D + 0x420, 0) != 0) r |= 0x40;
    if (fn_1_4B5BC(D + 0x430, 0) != 0) r |= 0x4;
    if (fn_1_4B5BC(D + 0x440, 0) != 0) r |= 0x20000;
    if (fn_1_4B5BC(D + 0x450, 0) != 0) r |= 0x10000;
    if (fn_1_4B5BC(D + 0x45C, 0) != 0) r |= 0x8000;
    if (fn_1_4B5BC(D + 0x46C, 0) != 0) r |= 0x40000;
    if (fn_1_4B5BC(D + 0x478, 0) != 0) r |= 0x100000;
    if (fn_1_4B5BC(D + 0x488, 0) != 0) r |= 0x80000;
    if (fn_1_4B5BC(D + 0x498, 0) != 0) r |= 0x100;
    if (fn_1_4B5BC(D + 0x4A4, 0) != 0) r |= 0x80;
    if (fn_1_4B5BC(D + 0x4B4, 0) != 0) r |= 0x20;
    if (fn_1_4B5BC(D + 0x4C4, 0) != 0) r |= 0x800;
    return r;
}

// Inverse of fn_1_44CD0.
extern "C" void fn_1_44EB0(u32 mask) {
    char* D = lbl_1_data_5BA8;
    fn_1_4BC60(D + 0x3EC, (mask >> 12) & 1);
    fn_1_4BC60(D + 0x3F8, (mask >> 4) & 1);
    fn_1_4BC60(D + 0x404, (mask >> 3) & 1);
    fn_1_4BC60(D + 0x414, (mask >> 1) & 1);
    fn_1_4BC60(D + 0x420, (mask >> 6) & 1);
    fn_1_4BC60(D + 0x430, (mask >> 2) & 1);
    fn_1_4BC60(D + 0x440, (mask >> 17) & 1);
    fn_1_4BC60(D + 0x450, (mask >> 16) & 1);
    fn_1_4BC60(D + 0x45C, (mask >> 15) & 1);
    fn_1_4BC60(D + 0x46C, (mask >> 18) & 1);
    fn_1_4BC60(D + 0x478, (mask >> 20) & 1);
    fn_1_4BC60(D + 0x488, (mask >> 19) & 1);
    fn_1_4BC60(D + 0x498, (mask >> 8) & 1);
    fn_1_4BC60(D + 0x4A4, (mask >> 7) & 1);
    fn_1_4BC60(D + 0x4B4, (mask >> 5) & 1);
    fn_1_4BC60(D + 0x4C4, (mask >> 11) & 1);
}
