// cri unit .text 0x801CE450-0x801CE874
// fn_801CE450 scans a byte stream for a 12-byte record (fn_801B524C finds the marker),
// fn_801CE584 looks for a record at offsets 0..3 of a stream through a 0x800-byte copy.

typedef unsigned int u32;
#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
u32 fn_801B524C(u32 p, int count, int limit);
int fn_801CC768(void* p, int count, int* out);
void* memcpy(void*, const void*, unsigned long);
extern char lbl_801EBC58[];
extern char lbl_801EBE18[];
extern unsigned lbl_801EBCF8[];
extern char lbl_80280228[];
}

extern "C" int fn_801CE450(u32 p, int n, void* o) {
    while (n > 0) {
        u32 b = fn_801B524C(p, n, 0x40);
        unsigned char* r;
        int t;
        if (b == 0) return 0;
        n -= (int)(b - p) + 1;
        p = b + 1;
        r = (unsigned char*)b;
        t = r[7] & 0xF;
        if ((r[7] >> 4) != 0 && t >= 1 && t <= 8 && (r[10] & 0x20) != 0) {
            FI(o, 0x14) = ((r[5] >> 4) & 0xF) | (r[4] << 4);
            FI(o, 0x18) = r[6] | ((r[5] & 0xF) << 8);
            if (FI(o, 0x1C) == 0) {
                FI(o, 0x1C) = ((r[8] << 10) | (r[9] << 2) | ((r[10] >> 6) & 3)) * 50;
            }
            FI(o, 0x20) = (int)lbl_801EBCF8[t];
            FP(o, 0x8) = lbl_801EBE18;
            FI(o, 0x24) = (((r[11] >> 3) & 0x1F) | ((r[10] & 0x1F) << 5)) << 11;
            return 1;
        }
    }
    return 1;
}

// Copies n bytes from src to the 0x800-byte buffer and looks for a record in it.
static int scan_at(const unsigned char* src, int n, void* o) {
    unsigned char* c;
    int loc;
    if (n > 0x800) n = 0x800;
    // No sign check: retail passes a negative n to memcpy (len < 3).
    memcpy(lbl_80280228, src, (unsigned long)n);
    c = (unsigned char*)lbl_80280228;
    while (n > 0) {
        if (fn_801CC768(c, n, &loc) != 0) {
            FP(o, 0xC) = lbl_801EBC58;
            *((unsigned char*)o + 0x28) = c[7];
            FI(o, 0x2C) = (c[8] << 24) | (c[9] << 16) | (c[10] << 8) | c[11];
            return 1;
        }
        c += 4;
        n -= 4;
    }
    return 0;
}

extern "C" int fn_801CE584(const unsigned char* self, int len, void* o) {
    if (scan_at(self, len, o) != 0) return 1;
    if (scan_at(self + 2, len - 2, o) != 0) return 1;
    if (scan_at(self + 1, len - 1, o) != 0) return 1;
    if (scan_at(self + 3, len - 3, o) != 0) return 1;
    return 0;
}
