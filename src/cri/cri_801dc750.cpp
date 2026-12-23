// main unit .text 0x801DC750-0x801DD56C: record lookups (13 slots of 0x80 bytes
// at p->base, byte match on +0x198/+0x1D8) and fixed-offset field readers.
// Data is read byte by byte, so the code does not depend on byte order.

#pragma optimize_for_size off

struct CriRec {
    int kind;                   // +0x00
    unsigned char* base;        // +0x04, 13 slots of 0x80 bytes
    int pad08;
    int mode;                   // +0x0C
};

// retail gate: kind must be outside -1..1, mode must be 0x6B or >= 0x6E
#define CRI_GATE(p)                                                        \
    do {                                                                   \
        if ((p)->kind < 2 && (p)->kind >= -1) return 0;                    \
        if ((p)->mode != 0x6B && (p)->mode < 0x6E) return 0;               \
    } while (0)

static int cri_inC0(unsigned char c) { return c >= 0xC0 && c <= 0xDF; }
static int cri_inE0(unsigned char c) { return c >= 0xE0 && c <= 0xEF; }

// slot entry whose +0x198 (or +0x1D8) byte equals c; NULL if none
static unsigned char* cri_find(const CriRec* p, unsigned char c) {
    unsigned char* e = p->base;
    for (int i = 0; i < 13; i++, e += 0x80) {
        if (e[0x198] == c) {
            return e + 0x180;
        }
        if (e[0x1D8] == c) {
            return e + 0x1C0;
        }
    }
    return 0;
}

// little-endian value of the four bytes at m (retail lwz + byte swap)
static int cri_le32(const unsigned char* m) {
    return (int)((unsigned int)m[0] | ((unsigned int)m[1] << 8) |
                 ((unsigned int)m[2] << 16) | ((unsigned int)m[3] << 24));
}

extern "C" {

int fn_801DC750(CriRec* p, unsigned char c, int* out0, int* out1) {
    CRI_GATE(p);
    unsigned char* r = cri_find(p, c);
    if (r == 0 || !cri_inE0(c)) return 0;
    unsigned int a = r[0x1C];
    unsigned int b = r[0x1D];
    unsigned int d = r[0x1E];
    *out0 = (int)(((a << 4) | ((b >> 4) & 0xF)) & 0xFFF);
    *out1 = (int)(((b << 8) | d) & 0xFFF);
    return 1;
}

// the retail cmplwi against 0xFFFF after sign extension never matches: dropped
int fn_801DC8DC(CriRec* p, unsigned char c, int* out) {
    CRI_GATE(p);
    unsigned char* r = cri_find(p, c);
    if (r == 0 || !cri_inE0(c)) return 0;
    *out = (short)(r[0x1A] | (r[0x1B] << 8));
    return 1;
}

int fn_801DCA4C(CriRec* p, unsigned char c, int* out) {
    CRI_GATE(p);
    unsigned char* r = cri_find(p, c);
    if (r == 0 || !cri_inE0(c)) return 0;
    *out = r[0x19];
    return 1;
}

int fn_801DCB94(CriRec* p, unsigned char c, int* out) {
    CRI_GATE(p);
    unsigned char* r = cri_find(p, c);
    if (r == 0 || !cri_inC0(c)) return 0;
    *out = cri_le32(r + 0x1C);
    return 1;
}

int fn_801DCCEC(CriRec* p, unsigned char c, int* out) {
    CRI_GATE(p);
    unsigned char* r = cri_find(p, c);
    if (r == 0 || !cri_inC0(c)) return 0;
    *out = r[0x1B];
    return 1;
}

int fn_801DCE34(CriRec* p, unsigned char c, int* out) {
    CRI_GATE(p);
    unsigned char* r = cri_find(p, c);
    if (r == 0 || !cri_inC0(c)) return 0;
    if (r[0x19] != 1) return 0;
    *out = r[0x1A];
    return 1;
}

int fn_801DCF90(CriRec* p, unsigned char c, int* out) {
    CRI_GATE(p);
    unsigned char* r = cri_find(p, c);
    if (r == 0 || !cri_inC0(c)) return 0;
    *out = r[0x19];
    return 1;
}

int fn_801DD0D8(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = cri_le32(p->base + 0xC0);
    return 1;
}

int fn_801DD170(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = cri_le32(p->base + 0xBC);
    return 1;
}

int fn_801DD208(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = cri_le32(p->base + 0xB8);
    return 1;
}

int fn_801DD2A0(CriRec* p, int* out) {
    CRI_GATE(p);
    if (p->mode < 0x6E) return 0;
    *out = cri_le32(p->base + 0xB4);
    return 1;
}

int fn_801DD34C(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = p->base[0xB3];
    return 1;
}

int fn_801DD3D4(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = p->base[0xB2];
    return 1;
}

int fn_801DD45C(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = p->base[0xB1];
    return 1;
}

int fn_801DD4E4(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = p->base[0xB0];
    return 1;
}

}  // extern "C"
