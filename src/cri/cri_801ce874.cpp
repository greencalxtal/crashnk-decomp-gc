// cri unit .text 0x801CE874-0x801CEF80
// Probes the start of a stream for its format: MPEG audio frame headers, the 0x100 start-code
// spacing and the records of fn_801CE450 / fn_801CE584.

typedef unsigned char u8;
typedef unsigned int u32;
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

// MPEG audio frame header, one field per byte.
struct MpaHeader {
    u8 layer;
    u8 protection;
    u8 bitrate;
    u8 rate;
    u8 padding;
    u8 priv;
    u8 mode;
    u8 modeExt;
    u8 copyright;
    u8 original;
    u8 emphasis;
};

extern "C" {
int fn_801B1918(const unsigned char* p);
int fn_801B1C9C(void);
int fn_801B16C0(int a, void* b, int c, int* o1, int* o2);
void fn_801B1B8C(int h, int* out);
int fn_801B1C04(int handle);
void fn_801B0964(void* dst, const void* src, int n);
void* memset(void*, int, unsigned long);
int fn_801CE450(u32 p, int n, void* o);
int fn_801CE584(const unsigned char* self, int len, void* o);
void fn_801CF6E4(void* self);
int fn_801CF8D4(void* a, int b);
extern const int lbl_801EBD1C[4];
extern const int lbl_801EBD2C[5];
extern char lbl_801EBDD0[];
extern MpaHeader lbl_8027F988;
extern char lbl_8027F994[];
}

static inline const u8* find_code(const u8* p, int n, int code) {
    for (; n >= 4; p++, n--) {
        if (fn_801B1918(p) == code) return p;
    }
    return 0;
}

static inline int parse_header(const u8* p, MpaHeader* h) {
    if (p[0] != 0xFF) return 0;
    if ((p[1] & 0xF8) != 0xF8) return 0;
    h->layer = (p[1] >> 1) & 3;
    h->protection = p[1] & 1;
    h->bitrate = p[2] >> 4;
    h->rate = (p[2] >> 2) & 3;
    h->padding = (p[2] >> 1) & 1;
    h->priv = p[2] & 1;
    h->mode = p[3] >> 6;
    h->modeExt = (p[3] >> 4) & 3;
    h->copyright = (p[3] >> 3) & 1;
    h->original = (p[3] >> 2) & 1;
    h->emphasis = p[3] & 3;
    if (h->layer == 0) return 0;
    if (h->bitrate == 0xF) return 0;
    if (h->rate == 3) return 0;
    return 1;
}

static inline const u8* find_header(const u8* p, int n, MpaHeader* h) {
    for (; n >= 4; p++, n--) {
        if (parse_header(p, h)) return p;
    }
    return 0;
}

// Looks for the first valid frame header and records its format.
static inline int probe_audio(const u8* p, int n, void* o) {
    MpaHeader h;
    if (find_header(p, n, &h) == 0) return 0;
    if (h.layer == 2 && h.bitrate != 0 && h.rate == 0) {
        *((u8*)o + 0x28) = (u8)lbl_801EBD1C[h.mode];
        FI(o, 0x2C) = lbl_801EBD2C[h.rate];
    }
    lbl_8027F988 = h;
    return 1;
}

extern "C" void fn_801CE874(const u8* data, int len, void* o) {
    const u8* end = data + len;
    int max = FI(o, 0x10);
    while (len > 0) {
        const u8* p = find_code(data, len, 0x40000);
        if (p == 0) return;
        if (p[3] >= 0xC0 && p[3] <= 0xDF) {
            const u8* q;
            int used;
            int flags;
            int n;
            int h = fn_801B1C9C();
            if (h == 0) {
                n = end - p;
                q = p + (n > 6 ? 6 : n);
            } else {
                fn_801B16C0(h, (void*)p, end - p, &used, &flags);
                fn_801B1C04(h);
                q = p + used;
            }
            n = end - q;
            if (n >= max) n = max;
            if (fn_801CE584(q, n, o) != 0) return;
            if (probe_audio(q, n, o) != 0) return;
        }
        len -= (p - data) + 1;
        data = p + 1;
    }
}

// Size of the fixed-size packs, from the spacing of three 0x100 start codes: 0 if there are
// none, -1 if the spacing is uneven. total receives the value of the first pack's header.
static inline int pack_size(const u8* data, int len, int* total) {
    const u8* p1;
    const u8* p2;
    const u8* p3;
    int off;
    int size;
    int h;
    p1 = find_code(data, len, 0x10000);
    if (p1 == 0) return 0;
    off = p1 - data;
    p2 = find_code(p1 + 1, len - off - 1, 0x10000);
    if (p2 == 0) return 0;
    p3 = find_code(p2 + 1, len - (p2 - data) - 1, 0x10000);
    if (p3 == 0) return 0;
    size = p2 - p1;
    if (size != p3 - p2) return -1;
    if (off % size != 0) return -1;
    h = fn_801B1C9C();
    if (h != 0) {
        int used;
        int flags;
        fn_801B16C0(h, (void*)p1, len - off, &used, &flags);
        if (flags & 0x10000) {
            int info[6];
            fn_801B1B8C(h, info);
            fn_801B1C04(h);
            *total = info[2];
        }
    }
    return size;
}

extern "C" int fn_801CEAE0(const u8* data, int len, void* o) {
    int total = 0;
    int size = pack_size(data, len, &total);
    const u8* p;
    int n;
    int i;
    int step;
    if (size == 0) return 0;
    FI(o, 0x10) = size;
    if (size == -1) return 1;
    if (total != -1 && total > 0) FI(o, 0x1C) = total * 50;
    FP(o, 0x4) = lbl_801EBDD0;
    n = len;
    p = data;
    step = FI(o, 0x10);
    for (i = 0;; i++) {
        if (fn_801CF8D4((void*)p, n) != 0) {
            char* r = lbl_8027F994;
            int m = n < 0x800 ? n : 0x800;
            fn_801B0964(r + 0x94, p, m);
            FI(r, 0x90) = m;
            fn_801CF6E4(r);
            if (FI(r, 0) != 0 && FI(r, 0xC) > 0) FI(o, 0x1C) = FI(r, 0xC);
            break;
        }
        p += step;
        n -= step;
        if (i >= 3 || n <= 0) break;
    }
    fn_801CE874(data, len, o);
    fn_801CE450((u32)data, len, o);
    return 1;
}

extern "C" void fn_801CED70(const u8* data, int len, void* o) {
    memset(o, 0, 0x40);
    *((u8*)o + 0) = 0;
    *((u8*)o + 1) = 0;
    FI(o, 0x4) = 0;
    FI(o, 0x8) = 0;
    FI(o, 0xC) = 0;
    FI(o, 0x10) = 0;
    FI(o, 0x14) = 0;
    FI(o, 0x18) = 0;
    FI(o, 0x1C) = 0;
    FI(o, 0x20) = 0;
    FI(o, 0x24) = 0;
    *((u8*)o + 0x28) = 0;
    FI(o, 0x2C) = 0;
    if (fn_801CEAE0(data, len, o) != 0) return;
    if (fn_801CE450((u32)data, len, o) != 0) return;
    if (fn_801CE584(data, len, o) != 0) return;
    if (probe_audio(data, len, o) != 0) return;
}
