// cri unit .text 0x801BABD0-0x801BB2C0
//
// Table builders for the u16 lookup tables in .bss: fn_801BABD0 fills a
// caller-supplied 0x80-byte table, fn_801BAD78 fills lbl_8027F208 (0x100)
// and lbl_8027F1C8 (0x40), fn_801BB154 fills lbl_8027F308 (0x80, ends where
// the neighbour's lbl_8027F388 table starts). Values were checked
// entry-by-entry against the retail stores; the loop in fn_801BAD78 is the
// retail `mtctr 3` loop written out as a counted loop.

extern "C" {
extern unsigned short lbl_8027F1C8[];
extern unsigned short lbl_8027F208[];
extern unsigned short lbl_8027F308[];
}

// Retail fn_801BABD0: fills 64 halfwords of table as 32 pairs, returns table+0x80.
extern "C" void* fn_801BABD0(void* table) {
    unsigned short* p = (unsigned short*)table;
    p[0] = 0;
    p[1] = 0;
    p[2] = (unsigned short)-0x18f7;
    p[3] = (unsigned short)-0x24f7;
    p[4] = (unsigned short)-0x4f7;
    p[5] = (unsigned short)-0x8f7;
    p[6] = (unsigned short)-0x10f7;
    p[7] = (unsigned short)-0x20f7;
    p[8] = p[9] = (unsigned short)-0x45f8;
    p[10] = p[11] = (unsigned short)-0x49f8;
    p[12] = p[13] = (unsigned short)-0x51f8;
    p[14] = p[15] = (unsigned short)-0x61f8;
    p[16] = p[17] = 0x7908;
    p[18] = p[19] = 0x7508;
    p[20] = p[21] = 0x6d08;
    p[22] = p[23] = 0x5d08;
    p[24] = p[25] = (unsigned short)-0x59f8;
    p[26] = p[27] = (unsigned short)-0x65f8;
    p[28] = p[29] = 0x6508;
    p[30] = p[31] = 0x5908;
    p[32] = p[33] = (unsigned short)-0x14f8;
    p[34] = p[35] = (unsigned short)-0x28f8;
    p[36] = p[37] = (unsigned short)-0xcf8;
    p[38] = p[39] = (unsigned short)-0x30f8;
    p[40] = p[41] = (unsigned short)-0x55f8;
    p[42] = p[43] = (unsigned short)-0x69f8;
    p[44] = p[45] = (unsigned short)-0x4df8;
    p[46] = p[47] = (unsigned short)-0x71f8;
    p[48] = p[49] = 0x6908;
    p[50] = p[51] = 0x5508;
    p[52] = p[53] = 0x7108;
    p[54] = p[55] = 0x4d08;
    p[56] = p[57] = (unsigned short)-0x1cf8;
    p[58] = p[59] = (unsigned short)-0x2cf8;
    p[60] = p[61] = (unsigned short)-0x34f8;
    p[62] = p[63] = (unsigned short)-0x38f8;
    return (char*)table + 0x80;
}

// Retail fn_801BAD78: lbl_8027F208 (0x100 bytes) and lbl_8027F1C8 (0x40 bytes).
extern "C" void fn_801BAD78(void) {
    unsigned short* p = lbl_8027F208;
    unsigned short* q = lbl_8027F1C8;
    int i;

    for (i = 0; i < 24; i++) {
        p[i] = 0x7f;
    }
    p[24] = 0x0b10;
    p[25] = 0x0bf0;
    p[26] = 0x0b0f;
    p[27] = 0x0bf1;
    p[28] = 0x0b0e;
    p[29] = 0x0bf2;
    p[30] = 0x0b0d;
    p[31] = 0x0bf3;
    p[32] = 0x0b0c;
    p[33] = 0x0bf4;
    p[34] = 0x0b0b;
    p[35] = 0x0bf5;
    p[36] = p[37] = 0x0a0a;
    p[38] = p[39] = 0x0af6;
    p[40] = p[41] = 0x0a09;
    p[42] = p[43] = 0x0af7;
    p[44] = p[45] = 0x0a08;
    p[46] = p[47] = 0x0af8;

    // Retail mtctr loop, three 16-entry blocks; n counts 7, 6, 5.
    for (i = 0; i < 3; i++) {
        int n = 7 - i;
        unsigned short lo = (unsigned short)((n & 0xff) | 0x800);
        unsigned short hi = (unsigned short)(((-n) & 0xff) | 0x800);
        int j;
        for (j = 0; j < 8; j++) {
            p[48 + 16 * i + j] = lo;
            p[48 + 16 * i + 8 + j] = hi;
        }
    }

    for (i = 96; i < 112; i++) {
        p[i] = 0x0704;
    }
    for (i = 112; i < 128; i++) {
        p[i] = 0x07fc;
    }

    q[0] = q[1] = 0x007f;
    q[2] = 0x0503;
    q[3] = 0x05fd;
    q[4] = q[5] = 0x0402;
    q[6] = q[7] = 0x04fe;
    q[8] = q[9] = q[10] = q[11] = 0x0301;
    q[12] = q[13] = q[14] = q[15] = 0x03ff;
    for (i = 16; i < 32; i++) {
        q[i] = 0x0100;
    }
}

// Retail fn_801BB154: lbl_8027F308 (0x80 bytes).
extern "C" void fn_801BB154(void) {
    unsigned short* s = lbl_8027F308;
    int i;

    s[0] = 0x1f00;
    s[1] = 0x1106;
    s[2] = 0x1606;
    s[3] = 0x1a06;
    s[4] = s[5] = 0x1e05;
    s[6] = s[7] = 0x0105;
    for (i = 8; i < 12; i++) {
        s[i] = 0x0804;
    }
    for (i = 12; i < 16; i++) {
        s[i] = 0x0a04;
    }
    for (i = 16; i < 24; i++) {
        s[i] = 0x0403;
    }
    for (i = 24; i < 32; i++) {
        s[i] = 0x0603;
    }
    for (i = 32; i < 48; i++) {
        s[i] = 0x0c02;
    }
    for (i = 48; i < 64; i++) {
        s[i] = 0x0e02;
    }
}
