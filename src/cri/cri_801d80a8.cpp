// CRI unit, DOL .text 0x801D80A8..0x801D85A0: picks the time base of the
// stream information block (self+0x2908) and derives the total at +0xD94.

#define FI(p, o) (*(int*)((char*)(p) + (o)))
#define FP(p, o) (*(void**)((char*)(p) + (o)))

extern "C" {
int fn_801CE3C4(void* self);
void* fn_801CF0A8(void* self);
int fn_801CFB04(void* self);
int fn_801CFBFC(void* self, unsigned code);
int fn_801D862C(void* self, int k);
int fn_801DA0A4(void* self, int k);
int fn_801DE390(int a, int b, int c);
}

static inline int waiting(void* self, char* info, int k, int k2, int off, int* present) {
    if (fn_801DA0A4(self, k) != 0 && fn_801D862C(self, k2) == 1) {
        *present = 1;
        return FI(info, off) == 0;
    }
    *present = 0;
    return 0;
}

static inline void calc_total(char* info) {
    if (FI(info, 0xdbc) > 0) {
        FI(info, 0xd94) = FI(info, 0xdbc);
        return;
    }
    int a = FI(info, 0xdb0);
    int b = FI(info, 0xdb4);
    int c = FI(info, 0xdb8);
    if (a > 0 && b > 0) {
        FI(info, 0xd94) = fn_801DE390(a, c, b);
    } else if (FI(info, 4) > 0) {
        FI(info, 0xd94) = FI(info, 4);
    } else {
        if (a <= 0) a = FI(info, 0xd98);
        if (b <= 0) {
            b = FI(info, 0xd9c);
            c = FI(info, 0xda0);
        }
        if (a > 0 && b > 0) {
            FI(info, 0xd94) = fn_801DE390(a, c, b);
        } else {
            FI(info, 0xd94) = FI(info, 4);
        }
    }
}

extern "C" {
void fn_801D80A8(void* self) {
    char* info = (char*)FP(self, 0x2908);
    if (FI(info, 0) != 0) return;
    int has3, has2;
    if (waiting(self, info, 3, 6, 0xcfc, &has3)) return;
    if (waiting(self, info, 2, 5, 0xac4, &has2)) return;
    int total, rate;
    if (fn_801DA0A4(self, 1) != 0) {
        FI(info, 0x8a0) = 1;
        if (FI(info, 0xc) != 0 && FI(info, 0x18) > 0) {
            if (FI(info, 0xdb0) > 0 && FI(info, 0x40) > 0) {
                total = fn_801DE390(FI(info, 0xdb0), 1000, FI(info, 0x40));
            } else {
                total = FI(info, 0x18);
            }
        } else if (FI(info, 0xc) != 0 && (int)(long)fn_801CF0A8(self) < 0x6c) {
            total = (FI(info, 0x8a4) << 11) / 2018;
        } else {
            total = FI(info, 0x8a4);
        }
        rate = FI(info, 0x8a8);
    } else if (has2) {
        total = FI(info, 0xac8);
        rate = FI(info, 0xacc);
    } else if (has3) {
        total = FI(info, 0xd00);
        rate = FI(info, 0xd04);
    } else {
        return;
    }
    FI(info, 4) = total;
    FI(info, 8) = rate;
    FI(info, 0) = 1;
    calc_total((char*)FP(self, 0x2908));
}

void fn_801D8328(void* self) {
    if (FP(self, 0x2908) == 0) return;
    fn_801D80A8(self);
    char* info = (char*)FP(self, 0x2908);
    int* st = (int*)((char*)self + 0x290c);
    if (fn_801CE3C4(self) != 0) return;
    int changed = 0;
    if (FI(info, 0xd98) <= 0) {
        int v = st[1] == -3 ? 0 : FI(info, 0xdc0);
        if (v >= 0) {
            int n = -1;
            int sel = FI((char*)self + FI(self, 0x1ab4) * 0x74, 0x1190);
            int t = FI((char*)self + 0x1aa0, sel * 0x44 + 0x20);
            if (t >= 0) n = t;
            if (n != -1) {
                FI(info, 0xd98) = v + n;
                changed = 1;
            }
        }
    }
    if (FI(info, 0xd9c) <= 0 && FI(self, 0xd4c) > 0) {
        FI(info, 0xd9c) = FI(self, 0xd4c);
        changed = 1;
        FI(info, 0xda0) = FI(self, 0xd50);
    }
    if (changed) calc_total((char*)FP(self, 0x2908));
}

void fn_801D84C0(void* self, int a, int b) {
    char* info = (char*)FP(self, 0x2908);
    if (info == 0) return;
    if (FI(info, 0xda4) < 0) FI(info, 0xda4) = a;
    if (FI(info, 0xda8) < 0) FI(info, 0xda8) = b;
}

void fn_801D84F0(int* p) {
    p[0] = 0;
    p[1] = 0;
    p[2] = -3;
    p[3] = 1;
}

int fn_801D8510(void* self, void** data, int* size) {
    if (fn_801CFB04(self) != 0) return fn_801CFBFC(0, 0xff00011c);
    if (FI(self, 0x78) != 0) {
        *data = (char*)self + 0x10c;
        *size = FI(self, 0x108);
    } else {
        *data = 0;
        *size = 0;
    }
    return 0;
}
}
