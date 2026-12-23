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
extern "C" void fn_1_167D2C(int chan, int result);

extern "C" void fn_1_168718(int chan, int result);
