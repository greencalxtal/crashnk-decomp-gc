// CRI unit, DOL .text 0x801D54C0..0x801D5C08: library init, stream setup and
// frame slot selection. lbl_80282678 is the 0x70-byte global work block; frame
// slots are 0x78 bytes at wk+0x138, wk+0x134 of them.

#define FW(p, o) (*(int*)((char*)(p) + (o)))
#define FH(p, o) (*(short*)((char*)(p) + (o)))
#define FP(p, o) (*(void**)((char*)(p) + (o)))

extern "C" {
extern char lbl_80282678[];
extern char lbl_802826E8[];
int fn_801B7C58(void* h, int idx, int val);
int fn_801B822C(int a, void* b);
void fn_801CFAC4(int* lk);
void fn_801CFAE4(int* lk);
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
int fn_801D862C(void* self, int k);
int fn_801D8DA0(void* self, int a, int b);
int fn_801D5964(void* self);
void* memset(void* dst, int c, unsigned long n);

int fn_801D54C0(void) {
    int r = fn_801B822C(8, lbl_802826E8);
    if (r != 0) {
        return fn_801CFBFC(0, r == (int)0xff03ff05 ? 0xff000f13 : 0xff000f01);
    }
    memset(lbl_80282678 + 0x4c, 0, 0x24);
    memset(lbl_80282678 + 0x44, 0, 8);
    memset(lbl_80282678 + 4, 0, 0x40);
    FW(lbl_80282678, 0) = 0;
    return 0;
}

int fn_801D55A8(void* self, int base, int count, int size) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000185);
    char* s = (char*)FP(self, 0x1b30) + 0x8b8;
    FW(s, 0) = base;
    FW(s, 4) = count < 16 ? count : 16;
    FW(s, 8) = size;
    FW(s, 0xc) = base;
    FW(s, 0x10) = 0;
    for (int i = 0; i < FW(s, 4); i++) {
        FW(s, 0x14 + 8 * i) = base + size * (i + 1);
        FW(s, 0x18 + 8 * i) = 0;
    }
    return 0;
}

int fn_801D567C(void* self) {
    if (fn_801CFB04(self) != 0) {
        fn_801CFBFC(0, 0xff000183);
        return 0;
    }
    return fn_801D5964(self);
}

int fn_801D56D0(void* self, int idx, int val) {
    void* h = 0;
    if (self != 0) {
        if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff000181);
        h = FP(FP(self, 0x1b30), 0);
    }
    if (idx == 5) val = 0;
    if (fn_801B7C58(h, idx, val) != 0) return fn_801CFBFC(self, 0xff000f12);
    return 0;
}

// Lays out a Y plane and the two chroma offsets for a w x h picture at addr.
void fn_801D577C(int addr, int w, int h, void* out) {
    int aw = (w + 15) / 16 * 16;
    int cstride = (aw / 2 + 31) / 32 * 32;
    int ystride = (aw + 31) / 32 * 32;
    int ah = (h + 15) / 16 * 16;
    FH(out, 0xe) = ystride;
    FH(out, 0xc) = cstride;
    FW(out, 8) = addr;
    FW(out, 0) = FW(out, 8) + ah * ystride;
    FW(out, 4) = FW(out, 0) + ah / 2 * cstride;
}

// Copies the 9-word setup block into the global block and rounds sizes to 32.
void fn_801D5804(const int* src, const int* pair, const int* sizes) {
    char* g = lbl_80282678;
    int* dst = (int*)(g + 0x4c);
    for (int i = 0; i < 9; i++) dst[i] = src[i];
    dst[4] = 0;
    dst[8] = 0;
    FW(g, 0x44) = (pair[0] + 31) & ~31;
    FW(g, 0x48) = (pair[1] + 31) & ~31;
    int* tab = (int*)(g + 4);
    for (int k = 0; k < 16; k++) tab[k] = k < src[7] ? (sizes[k] + 31) & ~31 : 0;
}

static int newer(const char* a, const char* b) {
    return a == 0 || FW(a, 8) > FW(b, 8);
}

int fn_801D5964(void* self) {
    int lk;
    fn_801CFAE4(&lk);
    char* wk = (char*)FP(self, 0x1b30);
    char* second = 0;
    char* first = 0;
    int count = 0;
    char* s = wk + 0x138;
    for (int i = 0; i < FW(wk, 0x134); i++, s += 0x78) {
        if (FW(s, 0) != 2 && FW(s, 0) != 4) continue;
        count++;
        if (newer(first, s)) {
            second = first;
            first = s;
        } else if (newer(second, s)) {
            second = s;
        }
    }
    int res;
    if (FW(self, 0x48) != 4) {
        res = 0;
    } else if (count <= 1) {
        res = 0;
    } else if (count == 2 && FW(wk, 0x7c) == 0) {
        res = 0;
    } else if (fn_801D862C(self, 0xf) == 0) {
        res = 1;
    } else {
        res = fn_801D8DA0(self, FW(second, 8), FW(second, 0xc)) != 0;
    }
    fn_801CFAC4(&lk);
    return res;
}

// Returns the ready slot with the lowest sequence word (0 when none or held).
void* fn_801D5AE4(void* self, int* last) {
    int lk;
    fn_801CFAE4(&lk);
    char* wk = (char*)FP(self, 0x1b30);
    char* first = 0;
    int count = 0;
    char* s = wk + 0x138;
    *last = 0;
    for (int i = 0; i < FW(wk, 0x134); i++, s += 0x78) {
        if (FW(s, 0) != 2 && FW(s, 0) != 4) continue;
        count++;
        if (newer(first, s)) first = s;
    }
    if (count == 1) {
        if (FW(wk, 0x7c) != 0) {
            *last = 1;
        } else if (FW(wk, 0x80) == 0) {
            first = 0;
        }
    }
    fn_801CFAC4(&lk);
    return first;
}

void fn_801D5BDC(void* p) {
    if (p == 0) return;
    FW(p, 0) = FW(p, 0) == 4 ? 2 : 0;
}
}
