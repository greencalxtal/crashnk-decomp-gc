// CRI unit, .text 0x801B999C..0x801BABD0 (next to cri_801b7d3c.cpp).
//
// The four functions are table initialisers: each stores a run of constant
// bytes (fn_801B999C, fn_801B9EA4, fn_801BA118) or halfwords (fn_801BA39C)
// into a .bss table. Retail unrolls every run into 32 stb/sth stores; here
// each run is one fill call. Byte values are identical and the halfword
// stores use the C u16 type, so nothing depends on the GameCube byte order.

extern unsigned char lbl_8027E8C8[];
extern unsigned char lbl_8027ECC8[];
extern unsigned char lbl_8027ED48[];

static void fill_u8(unsigned char* p, int n, unsigned char v) {
    int i;
    for (i = 0; i < n; i++) {
        p[i] = v;
    }
}

static void fill_u16(unsigned short* p, int n, unsigned short v) {
    int i;
    for (i = 0; i < n; i++) {
        p[i] = v;
    }
}

extern "C" void fn_801B999C(void) {
    unsigned char* p = lbl_8027E8C8;

    fill_u8(p, 0x100, 0x12);
    fill_u8(p + 0x100, 0x100, 0x22);
    fill_u8(p + 0x200, 0x80, 0x03);
    fill_u8(p + 0x280, 0x80, 0x33);
    fill_u8(p + 0x300, 0x80, 0x43);
    fill_u8(p + 0x380, 0x40, 0x54);
    fill_u8(p + 0x3C0, 0x20, 0x65);
    fill_u8(p + 0x3E0, 0x10, 0x76);
    fill_u8(p + 0x3F0, 8, 0x87);
    fill_u8(p + 0x3F8, 4, 0x98);
    fill_u8(p + 0x3FC, 2, 0xA9);
    fill_u8(p + 0x3FE, 2, 0xB9);
}

extern "C" void fn_801B9EA4(void) {
    unsigned char* p = lbl_8027ECC8;

    fill_u8(p, 0x20, 0x02);
    fill_u8(p + 0x20, 0x20, 0x12);
    fill_u8(p + 0x40, 0x20, 0x22);
    fill_u8(p + 0x60, 0x10, 0x33);
    fill_u8(p + 0x70, 8, 0x44);
    fill_u8(p + 0x78, 4, 0x55);
    fill_u8(p + 0x7C, 2, 0x66);
    fill_u8(p + 0x7E, 1, 0x77);
    fill_u8(p + 0x7F, 1, 0x88);
}

extern "C" void fn_801BA118(void) {
    unsigned char* p = lbl_8027ED48;

    fill_u8(p, 0x20, 0x12);
    fill_u8(p + 0x20, 0x20, 0x22);
    fill_u8(p + 0x40, 0x10, 0x03);
    fill_u8(p + 0x50, 0x10, 0x33);
    fill_u8(p + 0x60, 0x10, 0x43);
    fill_u8(p + 0x70, 8, 0x54);
    fill_u8(p + 0x78, 4, 0x65);
    fill_u8(p + 0x7C, 2, 0x76);
    fill_u8(p + 0x7E, 2, 0x87);
}

// Writes 448 halfwords (0x380 bytes) and returns the pointer just past them.
extern "C" unsigned short* fn_801BA39C(unsigned short* dst) {
    unsigned short* p = dst;

    fill_u16(p, 4, 0xA207);
    fill_u16(p + 4, 4, 0x9207);
    fill_u16(p + 8, 4, 0x8A07);
    fill_u16(p + 12, 4, 0x8607);
    fill_u16(p + 16, 4, 0x6107);
    fill_u16(p + 20, 4, 0x5107);
    fill_u16(p + 24, 4, 0x4907);
    fill_u16(p + 28, 4, 0x4507);
    fill_u16(p + 32, 8, 0xFF06);
    fill_u16(p + 40, 8, 0xC306);
    fill_u16(p + 48, 8, 0x2406);
    fill_u16(p + 56, 8, 0x1806);
    p += 64;

    fill_u16(p, 16, 0xBE05);
    fill_u16(p + 16, 16, 0x8205);
    fill_u16(p + 32, 16, 0x7D05);
    fill_u16(p + 48, 16, 0x4105);
    fill_u16(p + 64, 16, 0x3805);
    fill_u16(p + 80, 16, 0x3405);
    fill_u16(p + 96, 16, 0x2C05);
    fill_u16(p + 112, 16, 0x1C05);
    fill_u16(p + 128, 16, 0x2805);
    fill_u16(p + 144, 16, 0x1405);
    fill_u16(p + 160, 16, 0x3005);
    fill_u16(p + 176, 16, 0x0C05);
    p += 192;

    fill_u16(p, 32, 0x2004);
    fill_u16(p + 32, 32, 0x1004);
    fill_u16(p + 64, 32, 0x0804);
    fill_u16(p + 96, 32, 0x0404);
    p += 128;

    fill_u16(p, 64, 0x3C03);
    p += 64;

    return p;
}
