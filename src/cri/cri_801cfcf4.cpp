// cri unit .text 0x801CFCF4-0x801CFEDC
// Tears down the CRI state block lbl_80280C3C: releases the eight sub-objects at +0x204
// (fn_801D6750 reports the last non-null result), resets the tables and returns
// the object from fn_801DA620 or else that last result.
// fn_801CFDBC builds the state from the record at its argument.

#define FI(p, off) (*(int*)((char*)(p) + (off)))
#define FP(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
extern char lbl_80280C3C[];
extern char lbl_80280C30[];
extern char lbl_801EBD40[];
extern char lbl_801EBEB8[];
int fn_801D6750(void* p);
void fn_801DA08C(void* p);
void fn_801CE128(void* p);
void fn_801CE12C(void* p);
void* fn_801DA620(void* p);
int fn_801DA69C(void* p, int v);
void fn_801CFA78(void);
void fn_801AAF9C(void);
void fn_801AAFEC(void);
void fn_801D7E2C(void);
void fn_801CFA98(void);
void fn_801DE318(void* dst, int val, int words);
void fn_801B0964(void* dst, const void* src, int n);
void fn_801DA090(void* p, int v);
}

extern "C" int fn_801CFCF4(void) {
    char* g = lbl_80280C3C;
    int r30 = 0;
    int i;
    void* r31;
    for (i = 0; i < 8; i++) {
        void* q = FP(g, 0x204 + i * 4);
        if (q != 0) r30 = fn_801D6750(q);
    }
    fn_801DA08C(g + 0x1B0);
    fn_801CE128(g + 0x1BC);
    r31 = fn_801DA620(g + 0x1C0);
    fn_801CFA78();
    fn_801AAF9C();
    if (r31 != 0) return (int)(unsigned long)r31;
    return r30;
}

extern "C" int fn_801CFDBC(void* s) {
    char* g = lbl_80280C30;
    char* b = g + 0xC;
    int r;
    FI(g, 0x0) = 0x29D8;
    FP(g, 0x8) = lbl_801EBD40;
    fn_801AAFEC();
    fn_801DE318(b, 0, 0x89);
    fn_801B0964(b, lbl_801EBEB8, 0x190);
    FI(b, 0x190) = FI(s, 0x0);
    FI(b, 0x194) = FI(s, 0x4);
    FI(b, 0x198) = 0;
    FI(b, 0x19C) = 0;
    FI(b, 0x1A0) = 0;
    FI(b, 0x1A4) = 0;
    FI(b, 0x1A8) = 0;
    FI(b, 0x1AC) = 0;
    fn_801DA090(b + 0x1B0, FI(s, 0x4));
    fn_801CE12C(b + 0x1BC);
    FI(b, 0x1FC) = 0;
    FI(b, 0x200) = 0;
    FI(b, 0x204) = 0;
    FI(b, 0x208) = 0;
    FI(b, 0x20C) = 0;
    FI(b, 0x210) = 0;
    FI(b, 0x214) = 0;
    FI(b, 0x218) = 0;
    FI(b, 0x21C) = 0;
    FI(b, 0x220) = 0;
    r = fn_801DA69C(b + 0x1C0, FI(s, 0x0));
    if (r != 0) return r;
    fn_801D7E2C();
    fn_801CFA98();
    return 0;
}
