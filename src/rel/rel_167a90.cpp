// REL unit .text 0x167A90..0x16874C: card-object routines (fn_1_167A90 ..
// fn_1_168718). The object is a raw card block addressed by byte offsets (as in
// rel_167a78.cpp); the module global lbl_1_bss_48EE0 holds its pointer and
// lbl_1_bss_48EF0 is the CARDStat scratch buffer.
// fn_1_167D2C is the CARD state machine: its state word is at +0x30 and the
// dispatch covers states 2, 10, 12..17, 19, 20; other states fall back to 0.
// Equivalent: the vtable calls go through the retail slot offsets (+0x10, +0x78,
// +0xA4, +0xB8, +0xD0, +0xD4, +0x6C), not a declared class.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef void (*CbFn)(int, int);

struct CardStat {
    char fileName[32];
    int length;
    int time;
    unsigned char gameName[4];
    unsigned char company[2];
    unsigned char bannerFormat;
    unsigned char pad;
    int iconAddr;
    unsigned short iconFormat;
    unsigned short iconSpeed;
    int commentAddr;
};

extern "C" {
int CARDCheckAsync(int chan, CbFn cb);
int CARDClose(void* fileInfo);
int CARDFreeBlocks(int chan, int* byteNotUsed, int* filesNotUsed);
int CARDGetSerialNo(int chan, unsigned long long* serialNo);
int CARDGetStatus(int chan, int fileNo, CardStat* stat);
int CARDMountAsync(int chan, void* workArea, CbFn detach, CbFn attach);
int CARDSetStatusAsync(int chan, int fileNo, CardStat* stat, CbFn cb);
int CARDWriteAsync(void* fileInfo, const void* addr, int length, int offset, CbFn cb);
void* DVDGetCurrentDiskID();
int memcmp(const void* a, const void* b, unsigned long n);
void* memcpy(void*, const void*, unsigned long);
int fn_8018B070(char* fileInfo, char* addr, int length, int offset, CbFn cb);
extern void* lbl_1_bss_48EE0;
extern CardStat lbl_1_bss_48EF0;
void fn_1_167D2C(int chan, int result);
void fn_1_168718(int chan, int result);
}

static int& W(char* p, int o) { return *(int*)(p + o); }
static unsigned char& B(char* p, int o) { return *(unsigned char*)(p + o); }
static char*& P(char* p, int o) { return *(char**)(p + o); }

static void* V(char* self, int off) { return *(void**)(*(char**)(self + 4) + off); }
static void VC(char* self, int off) { ((void (*)(void*))V(self, off))(self); }
static void VC1(char* self, int off, int a) { ((void (*)(void*, int))V(self, off))(self, a); }
static int VR(char* self, int off) { return ((int (*)(void*))V(self, off))(self); }

// Glob match of a card file name against a pattern with '*' and '?'; the state
// machine mirrors the retail loop (a star is retried by backtracking to the
// last star, and a name that ends early does not backtrack).
static int card_glob(const char* n, const char* p) {
    const char* starP = 0;
    const char* starN = 0;
    while (*n != 0 && *p != '*') {
        if (*p != *n && *p != '?') {
            return 0;
        }
        p++;
        n++;
    }
    while (*n != 0) {
        if (*p == '*') {
            p++;
            if (*p == 0) {
                return 1;
            }
            starP = p;
            starN = n + 1;
        } else if (*p == *n || *p == '?') {
            p++;
            n++;
        } else {
            n = starN;
            p = starP;
            starN++;
        }
    }
    while (*p == '*') {
        p++;
    }
    return *p == 0;
}

extern "C" int fn_1_167A90(char* self, int idx, int a, int b) {
    char* p = self + (idx << 2);
    *(int*)(p + 0xD8) = a;
    *(int*)(p + 0xF8) = b;
    return 1;
}

// Finds the first file at or after fileNo whose game code, company and name
// match the disc ID and the pattern. Returns 0 with *outFileNo set, -4 when
// none matches, or the first other CARD error.
extern "C" int fn_1_167AA8(char* self, const char* pattern, int* outFileNo, int fileNo) {
    unsigned char* id = (unsigned char*)DVDGetCurrentDiskID();
    CardStat stat;
    for (; fileNo < 0x7F; fileNo++) {
        int r = CARDGetStatus(W(self, 0xC), fileNo, &stat);
        if (r == 0) {
            if (memcmp(stat.gameName, id, 4) == 0 && memcmp(stat.company, id + 4, 2) == 0 &&
                card_glob(stat.fileName, pattern)) {
                *outFileNo = fileNo;
                return 0;
            }
        } else if (r != -4) {
            return r;
        }
    }
    return -4;
}

extern "C" int fn_1_167C50(char* self) {
    if (B(self, 0x68) != 0) {
        W(self, 0x60) = -W(self, 0x5C);
        fn_1_167D2C(W(self, 0xC), 0);
        return 0;
    }
    if (W(self, 0x60) >= 0) {
        int r = CARDWriteAsync(self + 0xB4, P(self, 0x58), W(self, 0x5C), W(self, 0x60), fn_1_167D2C);
        if (r != 0) {
            return r;
        }
        return 0;
    }
    fn_1_167D2C(W(self, 0xC), 0);
    return 0;
}

extern "C" void fn_1_167CD4(char* self, int flag) {
    B(self, 0xB0) = 1;
    W(self, 0x64) = 0;
    B(self, 0x68) = (unsigned char)flag;
    W(self, 0x60) = -W(self, 0x5C);
    W(self, 0xC8) = -1;
    W(self, 0xCC) = -1;
    W(self, 0xD0) = 0;
    W(self, 0xD4) = 0;
    for (int i = 0; i < 8; i++) {
        W(self, 0xD8 + 4 * i) = 0;
        W(self, 0xF8 + 4 * i) = 0;
    }
}

// CARD state machine (the CARD completion callback and the step driver).
extern "C" void fn_1_167D2C(int chan, int result) {
    (void)chan;
    char* self = (char*)lbl_1_bss_48EE0;
    int r30 = result;
    unsigned st = (unsigned)W(self, 0x30);
    if (st > 0x14) {
        W(self, 0x30) = 0;
        return;
    }
    switch (st) {
    case 2: {
        int sub = W(self, 0x34);
        if (sub == 1) {
            r30 = CARDMountAsync(W(self, 0xC), P(self, 0x2C), fn_1_168718, fn_1_167D2C);
            if (r30 < 0) {
                W(self, 0x30) = -1;
                W(self, 0xC) = -1;
                W(self, 0x10) = -1;
                VC1(self, 0xD4, r30);
                return;
            }
            W(self, 0x34) = sub + 1;
            return;
        }
        if (sub == 2) {
            if (r30 == -6 || r30 == 0) {
                W(self, 0x34) = sub + 1;
                r30 = CARDCheckAsync(W(self, 0xC), fn_1_167D2C);
                if (r30 == -6) {
                    VC(self, 0x10);
                    W(self, 0x30) = -1;
                    VC1(self, 0xD0, 0xA);
                    return;
                }
                if (r30 >= 0) {
                    return;
                }
                VC(self, 0x10);
                W(self, 0x30) = -1;
                VC1(self, 0xD4, r30);
                return;
            }
            if (r30 == -0xD) {
                W(self, 0x30) = -1;
                VC1(self, 0xD4, r30);
                return;
            }
            W(self, 0xC) = -1;
            W(self, 0x10) = -1;
            W(self, 0x30) = -1;
            VC1(self, 0xD4, r30);
            return;
        }
        if (sub == 3) {
            if (r30 == -6) {
                VC(self, 0x10);
                W(self, 0x30) = -1;
                VC1(self, 0xD0, 0xA);
            } else if (r30 == 0) {
                r30 = CARDFreeBlocks(W(self, 0xC), (int*)(self + 0x40), (int*)(self + 0x44));
                if (r30 == 0) {
                    r30 = CARDGetSerialNo(W(self, 0xC), (unsigned long long*)(self + 0x48));
                    if (r30 == 0) {
                        W(self, 0x30) = 0;
                        return;
                    }
                }
            }
            VC(self, 0x10);
            W(self, 0x30) = -1;
            VC1(self, 0xD4, r30);
        }
        return;
    }
    case 12:
        if (r30 < 0) {
            W(self, 0x30) = -1;
            VC1(self, 0xD4, r30);
            B(self, 0xB0) = 0;
            return;
        }
        W(self, 0x30) = 0;
        B(self, 0xB0) = 1;
        W(self, 0x64) = 0;
        B(self, 0x68) = 0;
        W(self, 0x60) = -W(self, 0x5C);
        W(self, 0xC8) = -1;
        W(self, 0xCC) = -1;
        W(self, 0xD0) = 0;
        W(self, 0xD4) = 0;
        for (int i = 0; i < 8; i++) {
            W(self, 0xD8 + 4 * i) = 0;
            W(self, 0xF8 + 4 * i) = 0;
        }
        return;
    case 15:
        if (r30 == 0) {
            int sub = W(self, 0x34);
            if (sub == 0) {
                if (B(self, 0x68) != 0) {
                    r30 = CARDClose(self + 0xB4);
                    if (r30 == 0) {
                        B(self, 0xB0) = 0;
                        W(self, 0x30) = 0;
                    }
                } else {
                    int fileNo = W(self, 0xB8);
                    r30 = CARDGetStatus(W(self, 0xC), fileNo, &lbl_1_bss_48EF0);
                    if (r30 == 0) {
                        if (W(self, 0xC8) != -1) {
                            lbl_1_bss_48EF0.commentAddr = W(self, 0xC8);
                        }
                        if (W(self, 0xD0) != 0) {
                            lbl_1_bss_48EF0.bannerFormat =
                                (unsigned char)((lbl_1_bss_48EF0.bannerFormat & ~3) | W(self, 0xD0));
                        }
                        if (W(self, 0xCC) != -1) {
                            lbl_1_bss_48EF0.iconAddr = W(self, 0xCC);
                            lbl_1_bss_48EF0.bannerFormat =
                                (unsigned char)((lbl_1_bss_48EF0.bannerFormat & ~4) | W(self, 0xD4));
                            for (int i = 0; i < 8; i++) {
                                unsigned int m = 3u << (2 * i);
                                lbl_1_bss_48EF0.iconFormat = (unsigned short)(
                                    (lbl_1_bss_48EF0.iconFormat & ~m) | ((unsigned)W(self, 0xD8 + 4 * i) << (2 * i)));
                                lbl_1_bss_48EF0.iconSpeed = (unsigned short)(
                                    (lbl_1_bss_48EF0.iconSpeed & ~m) | ((unsigned)W(self, 0xF8 + 4 * i) << (2 * i)));
                            }
                        }
                        W(self, 0x34) = sub + 1;
                        r30 = CARDSetStatusAsync(W(self, 0xC), fileNo, &lbl_1_bss_48EF0, fn_1_167D2C);
                    }
                }
            } else if (sub == 1) {
                r30 = CARDClose(self + 0xB4);
                if (r30 == 0) {
                    B(self, 0xB0) = 0;
                    W(self, 0x30) = 0;
                }
            }
        }
        if (r30 != 0) {
            B(self, 0xB0) = 0;
            W(self, 0x30) = -1;
            VC1(self, 0xD4, r30);
        }
        return;
    case 20:
        if (r30 == 0) {
            W(self, 0x30) = 0;
            return;
        }
        W(self, 0x30) = -1;
        VC1(self, 0xD4, r30);
        return;
    case 10:
        if (r30 < 0) {
            W(self, 0x30) = -1;
            VC1(self, 0xD4, r30);
            return;
        }
        W(self, 0x30) = 0;
        return;
    case 19:
        if (W(self, 0x34) != 0) {
            return;
        }
        if (r30 == 0) {
            r30 = CARDGetSerialNo(W(self, 0xC), (unsigned long long*)(self + 0x48));
        }
        if (r30 < 0) {
            VC(self, 0x10);
            W(self, 0x30) = -1;
            VC1(self, 0xD4, r30);
            return;
        }
        W(self, 0x30) = 0;
        return;
    case 16:
    case 17:
        if (r30 == 0) {
            W(self, 0x30) = 0;
            return;
        }
        W(self, 0x30) = -1;
        VC1(self, 0xD4, r30);
        return;
    case 13:
        if (r30 == 0) {
            int n = W(self, 0x5C);
            int avail = W(self, 0x64) - W(self, 0x60);
            if (avail < n) {
                int m = n - avail;
                if (W(self, 0x54) < m) {
                    m = W(self, 0x54);
                }
                memcpy(P(self, 0x50), P(self, 0x58) + avail, m);
                ((void (*)(void*, char*, int))V(self, 0x6C))(self, P(self, 0x50), m);
                W(self, 0x64) += m;
                P(self, 0x50) += m;
                W(self, 0x54) -= m;
                if (W(self, 0x54) == 0) {
                    W(self, 0x30) = 0;
                    return;
                }
            }
            W(self, 0x60) = W(self, 0x64);
            r30 = fn_8018B070(self + 0xB4, P(self, 0x58), W(self, 0x5C), W(self, 0x64), fn_1_167D2C);
            if (r30 == 0) {
                return;
            }
        }
        W(self, 0x30) = -1;
        VC1(self, 0xD4, r30);
        return;
    case 14:
        if (r30 == 0) {
            if (W(self, 0x60) < 0) {
                W(self, 0x60) = W(self, 0x64);
            }
            int off = W(self, 0x64) - W(self, 0x60);
            int m = W(self, 0x54);
            if (W(self, 0x5C) - off < m) {
                m = W(self, 0x5C) - off;
            }
            memcpy(P(self, 0x58) + off, P(self, 0x50), m);
            W(self, 0x64) += m;
            P(self, 0x50) += m;
            W(self, 0x54) -= m;
            int len = W(self, 0x5C);
            if (W(self, 0x64) - W(self, 0x60) >= len) {
                W(self, 0x60) = -len;
                r30 = CARDWriteAsync(self + 0xB4, P(self, 0x58), len, W(self, 0x64) - VR(self, 0xA4), fn_1_167D2C);
                if (r30 != 0) {
                    W(self, 0x30) = -1;
                    VC1(self, 0xD4, r30);
                    return;
                }
            }
            if (W(self, 0x54) == 0) {
                W(self, 0x30) = 0;
            }
            return;
        }
        W(self, 0x30) = -1;
        VC1(self, 0xD4, r30);
        return;
    default:
        W(self, 0x30) = 0;
        return;
    }
}

extern "C" void fn_1_168718(int chan, int result) {
    (void)chan;
    (void)result;
    // The global is re-read before each store, as the retail code does.
    W((char*)lbl_1_bss_48EE0, 0xC) = -1;
    W((char*)lbl_1_bss_48EE0, 0x10) = -1;
    B((char*)lbl_1_bss_48EE0, 0xB0) = 0;
    W((char*)lbl_1_bss_48EE0, 0x64) = 0;
}
