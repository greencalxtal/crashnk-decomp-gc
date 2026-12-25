// cri unit .text 0x801DD56C-0x801DE318: CriRec field readers (byte-swapped
// words, halfword, byte), a string-number parser over the record's 0x20-byte
// text at +0x60, a 13-slot record lookup, a 0x14-byte pool (lbl_80294734) with
// a refcount in front of it (lbl_80294730), a word copy and a product compare.
// Data is read byte by byte, so the code does not depend on byte order.

#pragma optimize_for_size off

struct CriRec {
    int kind;                   // +0x00
    unsigned char* base;        // +0x04, 13 slots of 0x80 bytes
    unsigned int lim08;         // +0x08
    int mode;                   // +0x0C
};

struct CriPool {
    int cap;                    // +0x00 (lbl_80294734)
    int count;                  // +0x04
    int* arr;                   // +0x08, 16-byte entries
    const char* name;           // +0x0C (set by fn_801DE098)
    int pad10;
};

extern int lbl_80294730;                // refcount
extern struct CriPool lbl_80294734;     // pool
extern const char lbl_801EC2E8[];
extern const char lbl_801EC31C[];
extern const char lbl_801EC324[];

// retail gate: kind must be outside -1..1, mode must be 0x6B or >= 0x6E
#define CRI_GATE(p)                                                        \
    do {                                                                   \
        if ((p)->kind < 2 && (p)->kind >= -1) return 0;                    \
        if ((p)->mode != 0x6B && (p)->mode < 0x6E) return 0;               \
    } while (0)

extern "C" {
void* memset(void*, int, unsigned long);
void* memcpy(void*, const void*, unsigned long);
int memcmp(const void* a, const void* b, unsigned long n);
char* strstr(const char*, const char*);
}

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

// class of a byte: 0xC0, 0xE0, 0xBD or 0
static unsigned int cri_class(unsigned char c) {
    if (c >= 0xC0 && c <= 0xDF) return 0xC0;
    if (c >= 0xE0 && c <= 0xEF) return 0xE0;
    if (c == 0xBD || c == 0xBF) return 0xBD;
    return 0;
}

// decimal digits from *pp up to '.', ' ', NUL or a non-digit; *pp stops on that byte
static int cri_dec(const char** pp) {
    const char* s = *pp;
    int v = 0;
    for (;;) {
        int c = *s;
        if (c == '.' || c == ' ' || c == 0) break;
        if (c < '0' || c > '9') break;
        v = v * 10 + (c - '0');
        s++;
    }
    *pp = s;
    return v;
}

extern "C" {

int fn_801DD56C(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = cri_le32(p->base + 0x8C);
    return 1;
}

int fn_801DD604(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = (int)(short)(p->base[0x88] | (p->base[0x89] << 8));
    return 1;
}

int fn_801DD69C(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = p->base[0x84];
    return 1;
}

int fn_801DD724(CriRec* p, int* out) {
    CRI_GATE(p);
    *out = cri_le32(p->base + 0x80);
    return 1;
}

// "<4 chars>" in the text at +0x60 followed by two decimals: a and b
int fn_801DD7BC(CriRec* p, int* a, int* b) {
    char buf[0x21];
    const char* s;
    if (p->kind < 2 && p->kind >= -1) return 0;   // kind-only gate, no mode test here
    memset(buf, 0, 0x21);
    memcpy(buf, p->base + 0x60, 0x20);
    s = strstr(buf, lbl_801EC31C);
    if (s == 0) return 0;
    s += 4;
    *a = cri_dec(&s);
    s++;
    *b = cri_dec(&s);
    return 1;
}

int fn_801DD960(CriRec* p, unsigned char c, int* out) {
    unsigned char* e;
    unsigned int cls;
    if (p->mode < 0x6E) return 0;
    cls = cri_class(c);
    if (cls != 0xC0 && cls != 0xE0) return 0;
    CRI_GATE(p);
    e = cri_find(p, c);
    if (e == 0) return 0;
    *out = (e[0x20] == 1);
    return 1;
}

int fn_801DDCAC(CriRec* p, unsigned char c, int* out) {
    *out = 0;
    CRI_GATE(p);
    *out = cri_find(p, c) != 0;
    return 1;
}

// record header from the 0x8 field, then the text parse: mode = a * 100 + b
int fn_801DDD9C(CriRec* p, int* flag) {
    char buf[0x21];
    const char* s;
    int a;
    int b;
    *flag = 0;
    if (p->kind == 0) return 0;
    if (p->lim08 < 0x800) {
        p->kind = -1;
        return 0;
    }
    if (memcmp(p->base + 0x20, lbl_801EC324, 0x18) != 0) {
        p->kind = -1;
        return 0;
    }
    p->kind = 2;
    memset(buf, 0, 0x21);
    memcpy(buf, p->base + 0x60, 0x20);
    s = strstr(buf, lbl_801EC31C);
    if (s == 0) return 0;
    s += 4;
    a = cri_dec(&s);
    s++;
    b = cri_dec(&s);
    p->mode = a * 100 + b;
    *flag = 1;
    return 1;
}

// pool entry free: four words zeroed, count drops
void fn_801DDFD0(int* e) {
    e[0] = 0;
    e[1] = 0;
    e[2] = 0;
    e[3] = 0;
    lbl_80294734.count--;
}

// first free entry (or the last one scanned): flag 1, a, b; NULL if full
void* fn_801DDFFC(int a, int b) {
    struct CriPool* g = &lbl_80294734;
    int* e = g->arr;
    int* r8 = 0;
    int i;
    if (g->count >= g->cap) return 0;
    for (i = 0; i < g->cap; i++, e += 4) {
        r8 = e;
        if (e[0] == 0) break;
    }
    r8[0] = 1;
    r8[1] = a;
    r8[2] = b;
    g->count++;
    return r8;
}

void fn_801DE068(void) {
    int v = lbl_80294730 - 1;
    lbl_80294730 = v;
    if (v > 0) return;
    lbl_80294734.cap = 0;
    lbl_80294734.count = 0;
    lbl_80294734.arr = 0;
}

void fn_801DE098(int cap, int* arr) {
    if (lbl_80294730 > 0) return;
    lbl_80294730 = lbl_80294730 + 1;
    lbl_80294734.name = lbl_801EC2E8;
    for (int i = 0; i < cap; i++) {  // retail stores the words itself, no memset
        arr[i * 4] = 0;
        arr[i * 4 + 1] = 0;
        arr[i * 4 + 2] = 0;
        arr[i * 4 + 3] = 0;
    }
    lbl_80294734.cap = cap;
    lbl_80294734.count = 0;
    lbl_80294734.arr = arr;
}

// (a * d) <= (b * c), in doubles as retail does
int fn_801DE1CC(int a, int b, int c, int d) {
    double x = (double)a * (double)d;
    double y = (double)b * (double)c;
    return x <= y;
}

// copies n 4-byte words
void fn_801DE254(void* dst, const void* src, unsigned int words) {
    unsigned int* d = (unsigned int*)dst;
    const unsigned int* s = (const unsigned int*)src;
    unsigned int i;
    for (i = 0; i < words; i++) {
        d[i] = s[i];
    }
}

}
