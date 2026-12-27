// CRI MPS/GC table builders and copy kernels (.text 0x801BB2C0..0x801BCE54).
// The surrounding 0x801AF290..0x801E6100 range is CRI middleware
// (docs/CENSUS.md). Flags: cflags_engine in configure.py (GC/2.7).
//
// fn_801BB2C0/BB374/BB730/BBAF4 fill the u16 lookup tables in .bss at
// lbl_8027F388..lbl_8027F6C8: a run of 0x240 / pattern entries built from a
// decreasing base (`v`, step -0x10) OR-ed with per-slot masks. Retail
// unrolls the head stores and uses ctr loops for the regular sections; the
// loops below mirror those sections. Tables were verified entry-by-entry
// against the retail stores.
// fn_801BC0B0 is the init that runs every table builder and installs the
// pointer table at lbl_8027E2C8+0x1600. The remaining functions are the
// offset/geometry helpers and the plane copy kernels around them.

extern "C" void fn_801B9268(void);
extern "C" void fn_801B9530(void);
extern "C" void fn_801B999C(void);
extern "C" void fn_801B9EA4(void);
extern "C" void fn_801BA118(void);
extern "C" void fn_801BA39C(void*);
extern "C" void* fn_801BABD0(void* table);
extern "C" void fn_801BAD78(void);
extern "C" void fn_801BB154(void);
extern "C" void fn_801BB2C0(void);
extern "C" void fn_801BB374(void);
extern "C" void fn_801BB730(void);
extern "C" void fn_801BBAF4(void);
extern "C" void fn_801BC448(const int* out, const void* srcTab, const void* dstTab);
extern "C" void fn_801DE254(void* dst, const void* src, unsigned int size);

extern "C" {
extern unsigned short lbl_8027F388[];
extern unsigned short lbl_8027F3C8[];
extern unsigned short lbl_8027F408[];
extern unsigned short lbl_8027F508[];
extern unsigned short lbl_8027F548[];
extern unsigned short lbl_8027F648[];
extern unsigned short lbl_8027F6C8[];
extern unsigned char lbl_801EBB78[];
extern unsigned char lbl_8027E2C8[];
extern float lbl_801EBC28;
}

static inline int wordAt(const void* base, int off) {
    return *(const int*)((const char*)base + off);
}
static inline void setWord(void* base, int off, int value) {
    *(int*)((char*)base + off) = value;
}
static inline short halfAt(const void* base, int off) {
    return *(const short*)((const char*)base + off);
}
static inline unsigned char* bytePtrAt(void* base, int off) {
    return (unsigned char*)base + off;
}
// Retail fn_801BB2C0: fills the 32-entry table at lbl_8027F388. The
// `cmpwi r0,0x10; bgelr` on a self-loaded zero makes the 0xA01 run
// unconditional.
extern "C" void fn_801BB2C0(void) {
    unsigned short* p = lbl_8027F388;
    p[0] = 0x1106;
    p[1] = 0x1205;
    p[2] = 0x1A05;
    p[3] = 0x0105;
    p[4] = 0x0803;
    p[5] = 0x0803;
    p[6] = 0x0803;
    p[7] = 0x0803;
    p[8] = 0x0202;
    p[9] = 0x0202;
    p[10] = 0x0202;
    p[11] = 0x0202;
    p[12] = 0x0202;
    p[13] = 0x0202;
    p[14] = 0x0202;
    p[15] = 0x0202;
    p[16] = 0x0A01;
    p[17] = 0x0A01;
    p[18] = 0x0A01;
    p[19] = 0x0A01;
    p[20] = 0x0A01;
    p[21] = 0x0A01;
    p[22] = 0x0A01;
    p[23] = 0x0A01;
    p[24] = 0x0A01;
    p[25] = 0x0A01;
    p[26] = 0x0A01;
    p[27] = 0x0A01;
    p[28] = 0x0A01;
    p[29] = 0x0A01;
    p[30] = 0x0A01;
    p[31] = 0x0A01;
}

// Retail fn_801BB374: fills lbl_8027F408.. (128 entries) and the
// lbl_8027F3C8.. table (32 entries) that precedes it in .bss.
extern "C" void fn_801BB374(void) {
    unsigned short* p = lbl_8027F408;
    unsigned short* q = lbl_8027F3C8;
    int v, iter, j;

    p[0] = 0x240;
    p[1] = 0x240;
    p[2] = 0x240;
    p[3] = 0x240;
    p[4] = 0x240;
    p[5] = 0x240;
    p[6] = 0x240;
    p[7] = 0x240;
    p[8] = 0x240;
    p[9] = 0x240;
    p[10] = 0x240;
    p[11] = 0x240;
    p[12] = 0x240;
    p[13] = 0x240;
    p[14] = 0x240;
    p[15] = 0x240;
    p[16] = 0x240;
    p[17] = 0x240;
    p[18] = 0x240;
    p[19] = 0x240;
    p[20] = 0x240;
    p[21] = 0x240;
    p[22] = 0x240;
    p[23] = 0x240;
    p[8] = 0x23B;
    p[15] = 0x22B;
    p += 24;

    v = 0x210;
    for (iter = 0; iter < 2; iter++) {
        for (j = 0; j < 6; j++) {
            p[j] = (unsigned short)(v | 0xB);
            v -= 0x10;
        }
        p += 6;
    }

    for (v = 0x150; v >= 0x100; v -= 0x10) {
        p[0] = (unsigned short)(v | 0xA);
        p[1] = (unsigned short)(v | 0xA);
        p += 2;
    }

    v = 0xF0;
    for (iter = 0; iter < 2; iter++) {
        for (j = 0; j < 3; j++) {
            p[0] = (unsigned short)(v | 8);
            p[1] = (unsigned short)(v | 8);
            p[2] = (unsigned short)(v | 0x900B);
            p[3] = (unsigned short)(v | 0x980B);
            p[4] = (unsigned short)(v | 0xB00A);
            p[5] = (unsigned short)(v | 0xB00A);
            p[6] = (unsigned short)(v | 0xB80A);
            p[7] = (unsigned short)(v | 0xB80A);
            p += 8;
            v -= 0x10;
        }
    }

    for (v = 0x90; v >= 0x80; v -= 0x10) {
        p[0] = (unsigned short)(v | 7);
        p[1] = (unsigned short)(v | 7);
        p[2] = (unsigned short)(v | 0xA00B);
        p[3] = (unsigned short)(v | 0xA80B);
        p[4] = (unsigned short)(v | 0x900A);
        p[5] = (unsigned short)(v | 0x900A);
        p[6] = (unsigned short)(v | 0x980A);
        p[7] = (unsigned short)(v | 0x980A);
        p[8] = (unsigned short)(v | 0xB009);
        p[9] = (unsigned short)(v | 0xB009);
        p[10] = (unsigned short)(v | 0xB009);
        p[11] = (unsigned short)(v | 0xB009);
        p[12] = (unsigned short)(v | 0xB809);
        p[13] = (unsigned short)(v | 0xB809);
        p[14] = (unsigned short)(v | 0xB809);
        p[15] = (unsigned short)(v | 0xB809);
        p += 16;
    }

    q[0] = 0x240;
    q[1] = 0x240;
    q[2] = (unsigned short)(0x70 | 5);
    q[3] = (unsigned short)(0x60 | 5);
    q[4] = (unsigned short)(0x50 | 4);
    q[5] = (unsigned short)(0x50 | 4);
    q[6] = (unsigned short)(0x40 | 4);
    q[7] = (unsigned short)(0x40 | 4);
    q += 8;

    for (v = 0x30; v >= 0x20; v -= 0x10) {
        q[0] = (unsigned short)(v | 3);
        q[1] = (unsigned short)(v | 3);
        q[2] = (unsigned short)(v | 0xB005);
        q[3] = (unsigned short)(v | 0xB805);
        q += 4;
    }

    q[0] = (unsigned short)(0x10 | 1);
    q[1] = (unsigned short)(0x10 | 1);
    q[2] = (unsigned short)(0x10 | 0xA005);
    q[3] = (unsigned short)(0x10 | 0xA805);
    q[4] = (unsigned short)(0x10 | 0x9004);
    q[5] = (unsigned short)(0x10 | 0x9004);
    q[6] = (unsigned short)(0x10 | 0x9804);
    q[7] = (unsigned short)(0x10 | 0x9804);
    q[8] = (unsigned short)(0x10 | 0xB003);
    q[9] = (unsigned short)(0x10 | 0xB003);
    q[10] = (unsigned short)(0x10 | 0xB003);
    q[11] = (unsigned short)(0x10 | 0xB003);
    q[12] = (unsigned short)(0x10 | 0xB803);
    q[13] = (unsigned short)(0x10 | 0xB803);
    q[14] = (unsigned short)(0x10 | 0xB803);
    q[15] = (unsigned short)(0x10 | 0xB803);
}

// Retail fn_801BB730: same skeleton as fn_801BB374 for the
// lbl_8027F548.. table (128 entries) and lbl_8027F508.. (32 entries),
// with different masks in the regular sections.
extern "C" void fn_801BB730(void) {
    unsigned short* p = lbl_8027F548;
    unsigned short* q = lbl_8027F508;
    int v, iter, j;

    p[0] = 0x240;
    p[1] = 0x240;
    p[2] = 0x240;
    p[3] = 0x240;
    p[4] = 0x240;
    p[5] = 0x240;
    p[6] = 0x240;
    p[7] = 0x240;
    p[8] = 0x240;
    p[9] = 0x240;
    p[10] = 0x240;
    p[11] = 0x240;
    p[12] = 0x240;
    p[13] = 0x240;
    p[14] = 0x240;
    p[15] = 0x240;
    p[16] = 0x240;
    p[17] = 0x240;
    p[18] = 0x240;
    p[19] = 0x240;
    p[20] = 0x240;
    p[21] = 0x240;
    p[22] = 0x240;
    p[23] = 0x240;
    p[8] = 0x23B;
    p[15] = 0x22B;
    p += 24;

    v = 0x210;
    for (iter = 0; iter < 2; iter++) {
        for (j = 0; j < 6; j++) {
            p[j] = (unsigned short)(v | 0xB);
            v -= 0x10;
        }
        p += 6;
    }

    for (v = 0x150; v >= 0x100; v -= 0x10) {
        p[0] = (unsigned short)(v | 0xA);
        p[1] = (unsigned short)(v | 0xA80B);
        p += 2;
    }

    v = 0xF0;
    for (iter = 0; iter < 2; iter++) {
        for (j = 0; j < 3; j++) {
            p[0] = (unsigned short)(v | 8);
            p[1] = (unsigned short)(v | 0xA00B);
            p[2] = (unsigned short)(v | 0x880A);
            p[3] = (unsigned short)(v | 0x880A);
            p[4] = (unsigned short)(v | 0xA809);
            p[5] = (unsigned short)(v | 0xA809);
            p[6] = (unsigned short)(v | 0xA809);
            p[7] = (unsigned short)(v | 0xA809);
            p += 8;
            v -= 0x10;
        }
    }

    for (v = 0x90; v >= 0x80; v -= 0x10) {
        p[0] = (unsigned short)(v | 7);
        p[1] = (unsigned short)(v | 7);
        p[2] = (unsigned short)(v | 0xA00A);
        p[3] = (unsigned short)(v | 0xA00A);
        p[4] = (unsigned short)(v | 0x8809);
        p[5] = (unsigned short)(v | 0x8809);
        p[6] = (unsigned short)(v | 0x8809);
        p[7] = (unsigned short)(v | 0x8809);
        p[8] = (unsigned short)(v | 0xA808);
        p[9] = (unsigned short)(v | 0xA808);
        p[10] = (unsigned short)(v | 0xA808);
        p[11] = (unsigned short)(v | 0xA808);
        p[12] = (unsigned short)(v | 0xA808);
        p[13] = (unsigned short)(v | 0xA808);
        p[14] = (unsigned short)(v | 0xA808);
        p[15] = (unsigned short)(v | 0xA808);
        p += 16;
    }

    q[0] = 0x240;
    q[1] = 0x240;
    q[2] = (unsigned short)(0x70 | 5);
    q[3] = (unsigned short)(0x60 | 5);
    q[4] = (unsigned short)(0x50 | 4);
    q[5] = (unsigned short)(0x50 | 0xA805);
    q[6] = (unsigned short)(0x40 | 4);
    q[7] = (unsigned short)(0x40 | 0xA805);
    q += 8;

    for (v = 0x30; v >= 0x20; v -= 0x10) {
        q[0] = (unsigned short)(v | 3);
        q[1] = (unsigned short)(v | 0x8805);
        q[2] = (unsigned short)(v | 0xA804);
        q[3] = (unsigned short)(v | 0xA804);
        q += 4;
    }

    q[0] = (unsigned short)(0x10 | 1);
    q[1] = (unsigned short)(0x10 | 1);
    q[2] = (unsigned short)(0x10 | 0xA004);
    q[3] = (unsigned short)(0x10 | 0xA004);
    q[4] = (unsigned short)(0x10 | 0x8803);
    q[5] = (unsigned short)(0x10 | 0x8803);
    q[6] = (unsigned short)(0x10 | 0x8803);
    q[7] = (unsigned short)(0x10 | 0x8803);
    q[8] = (unsigned short)(0x10 | 0xA802);
    q[9] = (unsigned short)(0x10 | 0xA802);
    q[10] = (unsigned short)(0x10 | 0xA802);
    q[11] = (unsigned short)(0x10 | 0xA802);
    q[12] = (unsigned short)(0x10 | 0xA802);
    q[13] = (unsigned short)(0x10 | 0xA802);
    q[14] = (unsigned short)(0x10 | 0xA802);
    q[15] = (unsigned short)(0x10 | 0xA802);
}

// Retail fn_801BBAF4: fills lbl_8027F6C8.. (256 entries) and the
// lbl_8027F648.. table (64 entries) that precedes it.
extern "C" void fn_801BBAF4(void) {
    unsigned short* p = lbl_8027F6C8;
    unsigned short* q = lbl_8027F648;
    int v, iter, j;

    p[0] = 0x240;
    p[1] = 0x240;
    p[2] = 0x240;
    p[3] = 0x240;
    p[4] = 0x240;
    p[5] = 0x240;
    p[6] = 0x240;
    p[7] = 0x240;
    p[8] = 0x240;
    p[9] = 0x240;
    p[10] = 0x240;
    p[11] = 0x240;
    p[12] = 0x240;
    p[13] = 0x240;
    p[14] = 0x240;
    p[15] = 0x240;
    p += 16;
    p[0] = 0x23B;
    p[1] = 0x23B;
    p += 2;
    p[0] = 0x240;
    p[1] = 0x240;
    p[2] = 0x240;
    p[3] = 0x240;
    p[4] = 0x240;
    p[5] = 0x240;
    p[6] = 0x240;
    p[7] = 0x240;
    p[8] = 0x240;
    p[9] = 0x240;
    p[10] = 0x240;
    p[11] = 0x240;
    p += 12;
    p[0] = 0x22B;
    p[1] = 0x22B;
    p += 2;
    p[0] = 0x240;
    p[1] = 0x240;
    p[2] = 0x240;
    p[3] = 0x240;
    p[4] = 0x240;
    p[5] = 0x240;
    p[6] = 0x240;
    p[7] = 0x240;
    p[8] = 0x240;
    p[9] = 0x240;
    p[10] = 0x240;
    p[11] = 0x240;
    p[12] = 0x240;
    p[13] = 0x240;
    p[14] = 0x240;
    p[15] = 0x240;
    p += 16;

    v = 0x210;
    for (iter = 0; iter < 2; iter++) {
        for (j = 0; j < 6; j++) {
            p[0] = (unsigned short)(v | 0x440D);
            p[1] = (unsigned short)(v | 0x40C);
            p += 2;
            v -= 0x10;
        }
    }

    for (v = 0x150; v >= 0x100; v -= 0x10) {
        p[0] = (unsigned short)(v | 0x440C);
        p[1] = (unsigned short)(v | 0x440C);
        p[2] = (unsigned short)(v | 0x40B);
        p[3] = (unsigned short)(v | 0x40B);
        p += 4;
    }

    v = 0xF0;
    for (iter = 0; iter < 2; iter++) {
        for (j = 0; j < 3; j++) {
            p[0] = (unsigned short)(v | 0x440A);
            p[1] = (unsigned short)(v | 0x440A);
            p[2] = (unsigned short)(v | 0x440A);
            p[3] = (unsigned short)(v | 0x440A);
            p[4] = (unsigned short)(v | 0x440A);
            p[5] = (unsigned short)(v | 0x440A);
            p[6] = (unsigned short)(v | 0x440A);
            p[7] = (unsigned short)(v | 0x440A);
            p[8] = (unsigned short)(v | 0x409);
            p[9] = (unsigned short)(v | 0x409);
            p[10] = (unsigned short)(v | 0x409);
            p[11] = (unsigned short)(v | 0x409);
            p[12] = (unsigned short)(v | 0x409);
            p[13] = (unsigned short)(v | 0x409);
            p[14] = (unsigned short)(v | 0x409);
            p[15] = (unsigned short)(v | 0x409);
            p += 16;
            v -= 0x10;
        }
    }

    for (v = 0x90; v >= 0x80; v -= 0x10) {
        p[0] = (unsigned short)(v | 0x4409);
        p[1] = (unsigned short)(v | 0x4409);
        p[2] = (unsigned short)(v | 0x4409);
        p[3] = (unsigned short)(v | 0x4409);
        p[4] = (unsigned short)(v | 0x4409);
        p[5] = (unsigned short)(v | 0x4409);
        p[6] = (unsigned short)(v | 0x4409);
        p[7] = (unsigned short)(v | 0x4409);
        p[8] = (unsigned short)(v | 0x4409);
        p[9] = (unsigned short)(v | 0x4409);
        p[10] = (unsigned short)(v | 0x4409);
        p[11] = (unsigned short)(v | 0x4409);
        p[12] = (unsigned short)(v | 0x4409);
        p[13] = (unsigned short)(v | 0x4409);
        p[14] = (unsigned short)(v | 0x4409);
        p[15] = (unsigned short)(v | 0x4409);
        p += 16;
        p[0] = (unsigned short)(v | 0x408);
        p[1] = (unsigned short)(v | 0x408);
        p[2] = (unsigned short)(v | 0x408);
        p[3] = (unsigned short)(v | 0x408);
        p[4] = (unsigned short)(v | 0x408);
        p[5] = (unsigned short)(v | 0x408);
        p[6] = (unsigned short)(v | 0x408);
        p[7] = (unsigned short)(v | 0x408);
        p[8] = (unsigned short)(v | 0x408);
        p[9] = (unsigned short)(v | 0x408);
        p[10] = (unsigned short)(v | 0x408);
        p[11] = (unsigned short)(v | 0x408);
        p[12] = (unsigned short)(v | 0x408);
        p[13] = (unsigned short)(v | 0x408);
        p[14] = (unsigned short)(v | 0x408);
        p[15] = (unsigned short)(v | 0x408);
        p += 16;
    }

    q[0] = 0x240;
    q[1] = 0x240;
    q[2] = 0x240;
    q[3] = 0x240;
    q[4] = (unsigned short)(0x70 | 0x4407);
    q[5] = (unsigned short)(0x70 | 0x406);
    q[6] = (unsigned short)(0x60 | 0x4407);
    q[7] = (unsigned short)(0x60 | 0x406);
    q[8] = (unsigned short)(0x50 | 0x4406);
    q[9] = (unsigned short)(0x50 | 0x4406);
    q[10] = (unsigned short)(0x50 | 0x405);
    q[11] = (unsigned short)(0x50 | 0x405);
    q[12] = (unsigned short)(0x40 | 0x4406);
    q[13] = (unsigned short)(0x40 | 0x4406);
    q[14] = (unsigned short)(0x40 | 0x405);
    q[15] = (unsigned short)(0x40 | 0x405);
    q[16] = (unsigned short)(0x30 | 0x4405);
    q[17] = (unsigned short)(0x30 | 0x4405);
    q[18] = (unsigned short)(0x30 | 0x4405);
    q[19] = (unsigned short)(0x30 | 0x4405);
    q[20] = (unsigned short)(0x30 | 0x404);
    q[21] = (unsigned short)(0x30 | 0x404);
    q[22] = (unsigned short)(0x30 | 0x404);
    q[23] = (unsigned short)(0x30 | 0x404);
    q[24] = (unsigned short)(0x20 | 0x4405);
    q[25] = (unsigned short)(0x20 | 0x4405);
    q[26] = (unsigned short)(0x20 | 0x4405);
    q[27] = (unsigned short)(0x20 | 0x4405);
    q[28] = (unsigned short)(0x20 | 0x404);
    q[29] = (unsigned short)(0x20 | 0x404);
    q[30] = (unsigned short)(0x20 | 0x404);
    q[31] = (unsigned short)(0x20 | 0x404);
    q += 32;
    q[0] = (unsigned short)(0x10 | 0x4403);
    q[1] = (unsigned short)(0x10 | 0x4403);
    q[2] = (unsigned short)(0x10 | 0x4403);
    q[3] = (unsigned short)(0x10 | 0x4403);
    q[4] = (unsigned short)(0x10 | 0x4403);
    q[5] = (unsigned short)(0x10 | 0x4403);
    q[6] = (unsigned short)(0x10 | 0x4403);
    q[7] = (unsigned short)(0x10 | 0x4403);
    q[8] = (unsigned short)(0x10 | 0x4403);
    q[9] = (unsigned short)(0x10 | 0x4403);
    q[10] = (unsigned short)(0x10 | 0x4403);
    q[11] = (unsigned short)(0x10 | 0x4403);
    q[12] = (unsigned short)(0x10 | 0x4403);
    q[13] = (unsigned short)(0x10 | 0x4403);
    q[14] = (unsigned short)(0x10 | 0x4403);
    q[15] = (unsigned short)(0x10 | 0x4403);
    q += 16;
    q[0] = (unsigned short)(0x10 | 0x402);
    q[1] = (unsigned short)(0x10 | 0x402);
    q[2] = (unsigned short)(0x10 | 0x402);
    q[3] = (unsigned short)(0x10 | 0x402);
    q[4] = (unsigned short)(0x10 | 0x402);
    q[5] = (unsigned short)(0x10 | 0x402);
    q[6] = (unsigned short)(0x10 | 0x402);
    q[7] = (unsigned short)(0x10 | 0x402);
    q[8] = (unsigned short)(0x10 | 0x402);
    q[9] = (unsigned short)(0x10 | 0x402);
    q[10] = (unsigned short)(0x10 | 0x402);
    q[11] = (unsigned short)(0x10 | 0x402);
    q[12] = (unsigned short)(0x10 | 0x402);
    q[13] = (unsigned short)(0x10 | 0x402);
    q[14] = (unsigned short)(0x10 | 0x402);
    q[15] = (unsigned short)(0x10 | 0x402);
}

// Retail fn_801BC0B0: runs every table builder in address order, installs
// the pointer table at lbl_8027E2C8+0x1600 (defaults into the .bss tables
// and the rodata blob at lbl_801EBB78), then, when `arg` is non-null,
// copies the table heads into the arg block and rewrites the leading
// pointers at the arg block. fn_801DE254 is the (dst, src, size) copy
// helper the retail code calls for each copy.
extern "C" void fn_801BC0B0(void* arg) {
    unsigned char* g = lbl_8027E2C8;
    unsigned char* r = lbl_801EBB78;

    fn_801BBAF4();
    fn_801BB730();
    fn_801BB374();
    fn_801BB2C0();
    fn_801BB154();
    fn_801BAD78();
    fn_801BA39C(fn_801BABD0(bytePtrAt(g, 0xB00)));
    fn_801BA118();
    fn_801B9EA4();
    fn_801B999C();
    fn_801B9530();
    fn_801B9268();

    setWord(g, 0x1600, (int)(void*)g);
    setWord(g, 0x1604, (int)(void*)(r + 0xA0));
    setWord(g, 0x1608, (int)(void*)(r + 0x80));
    setWord(g, 0x160C, (int)(void*)(r + 0x60));
    setWord(g, 0x1610, (int)(void*)(r + 0x40));
    setWord(g, 0x1614, (int)(void*)(r + 0x20));
    setWord(g, 0x1618, (int)(void*)r);
    setWord(g, 0x161C, (int)(void*)(g + 0x200));
    setWord(g, 0x1620, (int)(void*)(g + 0x600));
    setWord(g, 0x1624, (int)(void*)(g + 0xA00));
    setWord(g, 0x1628, (int)(void*)(g + 0xA80));
    setWord(g, 0x162C, (int)(void*)(g + 0xB00));
    setWord(g, 0x1630, (int)(void*)(g + 0xF00));
    setWord(g, 0x1634, (int)(void*)(g + 0xF40));
    setWord(g, 0x1638, (int)(void*)(g + 0x1040));
    setWord(g, 0x163C, (int)(void*)(g + 0x10C0));
    setWord(g, 0x1640, (int)(void*)(g + 0x1100));
    setWord(g, 0x1644, (int)(void*)(g + 0x1140));
    setWord(g, 0x1648, (int)(void*)(g + 0x1240));
    setWord(g, 0x164C, (int)(void*)(g + 0x1280));
    setWord(g, 0x1650, (int)(void*)(g + 0x1380));
    setWord(g, 0x1654, (int)(void*)(g + 0x1400));

    if (arg != 0) {
        unsigned char* a = (unsigned char*)arg;
        setWord(g, 0x1600, (int)(void*)(a + 0x3B0));
        fn_801DE254(a + 0x3B0, g, 0x80);
        setWord(g, 0x1604, (int)(void*)(a + 0x3A0));
        fn_801DE254(a + 0x3A0, r + 0xA0, 4);
        setWord(g, 0x1608, (int)(void*)(a + 0x380));
        fn_801DE254(a + 0x380, r + 0x80, 8);
        setWord(g, 0x160C, (int)(void*)(a + 0x360));
        fn_801DE254(a + 0x360, r + 0x60, 8);
        setWord(g, 0x1610, (int)(void*)(a + 0x340));
        fn_801DE254(a + 0x340, r + 0x40, 8);
        setWord(g, 0x1614, (int)(void*)(a + 0x320));
        fn_801DE254(a + 0x320, r + 0x20, 8);
        setWord(g, 0x1618, (int)(void*)(a + 0x300));
        fn_801DE254(a + 0x300, r, 8);
        setWord(g, 0x1628, (int)(void*)(a + 0x280));
        fn_801DE254(a + 0x280, g + 0xA80, 0x20);
        setWord(g, 0x1624, (int)(void*)(a + 0x200));
        fn_801DE254(a + 0x200, g + 0xA00, 0x20);
        setWord(g, 0x1634, (int)(void*)(a + 0x100));
        fn_801DE254(a + 0x100, g + 0xF40, 0x40);
        setWord(g, 0x1630, (int)(void*)(a + 0xC0));
        fn_801DE254(a + 0xC0, g + 0xF00, 0x10);
        setWord(g, 0x163C, (int)(void*)(a + 0x80));
        fn_801DE254(a + 0x80, g + 0x10C0, 0x10);
        setWord(g, 0x1638, (int)(void*)a);
        fn_801DE254(a, g + 0x1040, 0x20);
    }
}

// Retail fn_801BC2DC: computes the signed less-than idiom
// ((0x5B0 ^ 0x5B0) >> 1) - (0x5B0 & (0x5B0 ^ 0x5B0)) < 0 on the constant
// 0x5B0, which is always false; the sole caller only tests for zero.
extern "C" int fn_801BC2DC(void) {
    return 0;
}

typedef int (*CriHookFn)(void* self);

// Retail fn_801BC2FC: q = arg1 / word[self+0x1D8], then writes the
// (scale 8 / scale 16) pair scaled by the geometry halves at geom+0xC/+0xE.
#ifndef PORT  // the host declares both
typedef struct { int quot; int rem; } div_t;
extern "C" div_t div(int numer, int denom);
#endif

extern "C" void fn_801BC2FC(void* self, int arg1, int* out, const void* geom) {
    int divisor = wordAt(self, 0x1D8);
    div_t d = div(arg1, divisor);
    out[0] = d.rem * 8 + d.quot * 8 * halfAt(geom, 0xC);
    out[1] = d.rem * 16 + d.quot * 16 * halfAt(geom, 0xE);
}

// Retail fn_801BC378: reads the signed byte pair at
// self + (arg1*2 + 0x1344) and writes the same scaled pair as BC2FC.
extern "C" void fn_801BC378(void* self, int arg1, int* out, const void* geom) {
    const signed char* pair = (const signed char*)((const char*)self + arg1 * 2 + 0x1344);
    int b0 = pair[0];
    int b1 = pair[1];
    out[0] = b1 * 8 + b0 * 8 * halfAt(geom, 0xC);
    out[1] = b1 * 16 + b0 * 16 * halfAt(geom, 0xE);
}

// Retail fn_801BC3C8: replays the hook at self+0x2A8 for the counters
// (end-limit+1 .. end-1), publishing each counter in self+0x308, and
// finally restores self+0x308 to end. self+0x314 is zeroed up front.
extern "C" void fn_801BC3C8(void* self, int limit) {
    int end = wordAt(self, 0x308);
    int cur = end - limit + 1;
    CriHookFn hook = (CriHookFn)(void*)wordAt(self, 0x2A8);
    setWord(self, 0x314, 0);
    while (cur < end) {
        setWord(self, 0x308, cur);
        hook(self);
        cur++;
    }
    setWord(self, 0x308, end);
}

static inline void copyBytes(unsigned char* dst, const unsigned char* src, int count) {
    int k;
    for (k = 0; k < count; k++) {
        dst[k] = src[k];
    }
}

// Retail fn_801BC448: copies two plane groups. Group 1 (out+0): four rows
// of two 8-byte chunks at dst/src word 0 and word 4, chunk stride
// stepC*8 between the halves and stepC*16 between rows. Group 2
// (out+4): sixteen 16-byte rows at word 8, row stride stepE*8. The step
// values are the signed halves at dst+0xC/+0xE divided by 8 (retail's
// srawi/addze pair is MWCC's signed divide-by-8 idiom). The dcbz cache
// ops on the aligned path have no architectural effect beyond the copies.
extern "C" void fn_801BC448(const int* out, const void* srcTab, const void* dstTab) {
    int off0 = out[0];
    int off1 = out[1];
    int stepC = halfAt(dstTab, 0xC) / 8;
    int stepE = halfAt(dstTab, 0xE) / 8;
    int row;

    for (row = 0; row < 4; row++) {
        unsigned char* s = (unsigned char*)(void*)wordAt(srcTab, 0) + off0 + row * stepC * 16;
        unsigned char* d = (unsigned char*)(void*)wordAt(dstTab, 0) + off0 + row * stepC * 16;
        copyBytes(d, s, 8);
        copyBytes(d + stepC * 8, s + stepC * 8, 8);
    }
    for (row = 0; row < 4; row++) {
        unsigned char* s = (unsigned char*)(void*)wordAt(srcTab, 4) + off0 + row * stepC * 16;
        unsigned char* d = (unsigned char*)(void*)wordAt(dstTab, 4) + off0 + row * stepC * 16;
        copyBytes(d, s, 8);
        copyBytes(d + stepC * 8, s + stepC * 8, 8);
    }

    for (row = 0; row < 16; row++) {
        unsigned char* s = (unsigned char*)(void*)wordAt(srcTab, 8) + off1 + row * stepE * 8;
        unsigned char* d = (unsigned char*)(void*)wordAt(dstTab, 8) + off1 + row * stepE * 8;
        copyBytes(d, s, 16);
    }
}

typedef void (*CriInitHookFn)(void* self, int arg, int* out, void* geom, void* geom2, void* last);

// Retail fn_801BC9D4: countdown loop. The entry decrement runs first, so
// count 1 runs zero iterations and the hook argument is the remaining
// count (count-1, count-2, ...). Each pass calls the init hook at
// self+0x290 into a stack pair, then fn_801BC448 on it. The hook's sixth
// argument register is never set by retail; it is forwarded from this
// function's own r7 (`last`).
extern "C" void fn_801BC9D4(void* self, int count, void* unused1, void* unused2, void* last) {
    (void)unused1;
    (void)unused2;
    unsigned int remaining = (unsigned int)count - 1;
    while (remaining != 0) {
        int out[2];
        int cur = wordAt(self, 0x308);
        CriInitHookFn hook = (CriInitHookFn)(void*)wordAt(self, 0x290);
        hook(self, (int)(remaining - (unsigned int)cur), out, bytePtrAt(self, 0x234), bytePtrAt(self, 0x244), last);
        fn_801BC448(out, bytePtrAt(self, 0x234), bytePtrAt(self, 0x244));
        remaining--;
    }
}

// Retail fn_801BCA5C: six plane rows from the table at table+4
// ({dst, stride} pairs). Each row converts 8 unsigned bytes from each of
// the two byte sources (desc+8, desc+0xC) into their rounded average,
// stored as clamped bytes; when the sign bit of the (per-plane left-shifted)
// flags word is set, the s16 residual at desc+4 is added as well. The +1
// rounding bias is the paired-single splat constant, and GQR5 (scale -1)
// doubles the residual on load and halves the sum on store. Retail's paired-single loads/stores (with dcbz on aligned
// destinations) are the same conversions as the loops below.
extern "C" void fn_801BCA5C(const void* desc, const void* table, int flags) {
    const short* srcC = (const short*)(void*)wordAt(desc, 4);
    const unsigned char* srcA = (const unsigned char*)(void*)wordAt(desc, 8);
    const unsigned char* srcB = (const unsigned char*)(void*)wordAt(desc, 0xC);
    const unsigned char* tbl = (const unsigned char*)table + 4;
    int bias = (int)lbl_801EBC28;
    int plane;

    for (plane = 0; plane < 6; plane++) {
        unsigned char* dst = (unsigned char*)(void*)wordAt(tbl, plane * 8);
        int stride = wordAt(tbl, plane * 8 + 4);
        int half;
        for (half = 0; half < 8; half++) {
            int k;
            for (k = 0; k < 8; k++) {
                int v = srcA[k] + srcB[k] + bias;
                if (flags < 0) {
                    v += srcC[k] * 2;
                }
                v >>= 1;
                if (v > 255) {
                    v = 255;
                } else if (v < 0) {
                    v = 0;
                }
                dst[k] = (unsigned char)v;
            }
            dst += stride;
            srcA += 8;
            srcB += 8;
            srcC += 8;
        }
        flags <<= 1;
    }
}
