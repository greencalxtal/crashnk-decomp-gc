// cri unit .text 0x801DB918-0x801DC750: record init (fn_801DB918) and the flagged
// key readers (same gate and 13-slot walk as cri_801dc750.cpp). Bytes are read one at a time.

#define CRI_AT(T, p, off) (*(T*)((unsigned char*)(p) + (off)))

extern "C" {
void* memset(void* dst, int val, unsigned long n);
char* strcpy(char* dst, const char* src);
unsigned long strlen(const char* s);

// the global name buffer (.bss 0x18): size of the area, its start, then the end pointer
struct CriText {
    int size;      // +0x00
    char* ptr;     // +0x04
    char* end8;    // +0x08
    char* cur;     // +0x0C
    int pad10;
    int pad14;
};
extern CriText lbl_80294718;
extern unsigned char lbl_801EC140[];   // .rodata 0x118: initial name bytes, 274 copied
}

// retail gate: state outside -1..1, key 0x6B or >= 0x6E
static int cri_gate_ok(unsigned char* p) {
    int kind = CRI_AT(int, p, 0x00);
    int mode = CRI_AT(int, p, 0x0C);
    if (kind < 2 && kind >= -1) return 0;
    if (mode != 0x6B && mode < 0x6E) return 0;
    return 1;
}

static int cri_inE0(unsigned char c) { return c >= 0xE0 && c <= 0xEF; }

// slot entry whose +0x198 (or +0x1D8) byte equals c; NULL if none
static unsigned char* cri_find(unsigned char* p, unsigned char c) {
    unsigned char* e = CRI_AT(unsigned char*, p, 0x04);
    for (int i = 0; i < 13; i++, e += 0x80) {
        if (e[0x198] == c) return e + 0x180;
        if (e[0x1D8] == c) return e + 0x1C0;
    }
    return 0;
}

// record for key c in E0..EF whose +0x20 flag is 1; NULL otherwise
static unsigned char* cri_flagged(unsigned char* p, unsigned char c) {
    if (!cri_gate_ok(p)) return 0;
    unsigned char* r = cri_find(p, c);
    if (r == 0 || !cri_inE0(c)) return 0;
    if (r[0x20] != 1) return 0;
    return r;
}

// shortcut: an if-chain instead of retail's 9-entry jump table (its .rodata is not in splits)
static int cri_rate(unsigned int i) {
    if (i == 1) return 23976;
    if (i == 2) return 24000;
    if (i == 3) return 25000;
    if (i == 4) return 29970;
    if (i == 5) return 30000;
    if (i == 6) return 50000;
    if (i == 7) return 59940;
    if (i == 8) return 60000;
    return 0;
}

extern "C" {

// memset(this, 0, 0x1C0) covers every zero store, so only the non-zero fields are set.
// The name buffer's counter (+0x19C) is incremented and zeroed again in retail: net 0.
void fn_801DB918(void* self) {
    unsigned char* p = (unsigned char*)self;
    memset(p, 0, 0x1C0);
    CRI_AT(int, p, 0x00) = 1;
    CRI_AT(int, p, 0x04) = 0;
    CRI_AT(int, p, 0x08) = 0;
    CRI_AT(int, p, 0x0C) = 1;
    CRI_AT(int, p, 0x10) = 0xA;
    memset(p + 0x18, 0, 0xF0);
    CRI_AT(int, p, 0x14) = 0;
    CRI_AT(int, p, 0x19C) = CRI_AT(int, p, 0x19C) + 1;
    CRI_AT(int, p, 0x10C) = 0;
    CRI_AT(int, p, 0x108) = 0;
    CRI_AT(int, p, 0x114) = 1;
    CRI_AT(int, p, 0x110) = 0;
    CRI_AT(int, p, 0x11C) = 0;
    CRI_AT(int, p, 0x118) = 0;
    CRI_AT(int, p, 0x124) = 1;
    CRI_AT(int, p, 0x120) = 0;
    CRI_AT(int, p, 0x12C) = 0;
    CRI_AT(int, p, 0x128) = 0;
    CRI_AT(int, p, 0x134) = 1;
    CRI_AT(int, p, 0x130) = 0;
    CRI_AT(int, p, 0x13C) = 0x412B;
    CRI_AT(int, p, 0x138) = 0;
    CRI_AT(int, p, 0x144) = 0xF4240;
    CRI_AT(int, p, 0x140) = 0;
    CRI_AT(int, p, 0x14C) = 0x30D40;
    CRI_AT(int, p, 0x148) = 0;
    CRI_AT(int, p, 0x154) = 0xF4240;
    CRI_AT(int, p, 0x150) = 0;
    CRI_AT(int, p, 0x15C) = -0x412B;
    CRI_AT(int, p, 0x158) = -1;
    CRI_AT(int, p, 0x164) = 0xF4240;
    CRI_AT(int, p, 0x160) = 0;
    CRI_AT(int, p, 0x16C) = -0x412B;
    CRI_AT(int, p, 0x168) = -1;
    CRI_AT(int, p, 0x174) = 0xF4240;
    CRI_AT(int, p, 0x170) = 0;
    CRI_AT(int, p, 0x17C) = -1;
    CRI_AT(int, p, 0x178) = -1;
    CRI_AT(int, p, 0x184) = 0;
    CRI_AT(int, p, 0x180) = 0;
    CRI_AT(int, p, 0x18C) = 0;
    CRI_AT(int, p, 0x188) = 0;
    CRI_AT(int, p, 0x190) = 0;
    CRI_AT(int, p, 0x194) = 0;
    CRI_AT(int, p, 0x198) = 0;
    CRI_AT(int, p, 0x19C) = 0;
    CRI_AT(int, p, 0x1A0) = 0;
    CRI_AT(int, p, 0x1A4) = 0;
    CRI_AT(int, p, 0x1A8) = 0;
    CRI_AT(int, p, 0x1AC) = 0;
    CRI_AT(int, p, 0x1B0) = 0;
    CRI_AT(int, p, 0x1B4) = 0;
    CRI_AT(int, p, 0x1B8) = 0;

    // copy the 274 initial name bytes to a stack buffer, then into the name buffer
    struct Names { unsigned char s[0x112]; };
    Names names = *(const Names*)lbl_801EC140;
    unsigned char* buf = names.s;
    if (lbl_80294718.ptr != 0) {
        memset(lbl_80294718.ptr, 0, lbl_80294718.size);
        lbl_80294718.cur = lbl_80294718.ptr;
        strcpy(lbl_80294718.ptr, (const char*)buf);
        lbl_80294718.cur = lbl_80294718.ptr + strlen((const char*)buf);
        lbl_80294718.end8 = lbl_80294718.cur;
    }
}

int fn_801DBAE8(void* self, unsigned char c, int* out) {
    unsigned char* r = cri_flagged((unsigned char*)self, c);
    if (r == 0) return 0;
    *out = r[0x26];
    if (*out > 0x3F) *out = -1;
    return 1;
}

int fn_801DBC7C(void* self, unsigned char c, int* out) {
    unsigned char* r = cri_flagged((unsigned char*)self, c);
    if (r == 0) return 0;
    *out = r[0x25];
    if (*out > 0x3F) *out = -1;
    return 1;
}

int fn_801DBE10(void* self, unsigned char c, int* out) {
    unsigned char* r = cri_flagged((unsigned char*)self, c);
    if (r == 0) return 0;
    *out = r[0x24];
    return 1;
}

int fn_801DBF90(void* self, unsigned char c, int* out) {
    unsigned char* r = cri_flagged((unsigned char*)self, c);
    if (r == 0) return 0;
    *out = (r[0x23] >> 4) & 1;
    return 1;
}

int fn_801DC114(void* self, unsigned char c, int* out) {
    unsigned char* r = cri_flagged((unsigned char*)self, c);
    if (r == 0) return 0;
    *out = r[0x23] & 1;
    return 1;
}

int fn_801DC298(void* self, unsigned char c, int* out) {
    unsigned char* r = cri_flagged((unsigned char*)self, c);
    if (r == 0) return 0;
    *out = r[0x22];
    return 1;
}

int fn_801DC418(void* self, unsigned char c, int* out) {
    unsigned char* r = cri_flagged((unsigned char*)self, c);
    if (r == 0) return 0;
    *out = r[0x21];
    return 1;
}

// no +0x20 flag here; the value is a rate picked by the byte at +0x1F
int fn_801DC598(void* self, unsigned char c, int* out) {
    unsigned char* p = (unsigned char*)self;
    if (!cri_gate_ok(p)) return 0;
    unsigned char* r = cri_find(p, c);
    if (r == 0 || !cri_inE0(c)) return 0;
    unsigned int idx = r[0x1F];
    *out = idx > 8 ? 0 : cri_rate(idx);
    return 1;
}

}
