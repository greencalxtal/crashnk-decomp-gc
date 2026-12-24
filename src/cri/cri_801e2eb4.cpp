// cri unit .text 0x801E2EB4-0x801E3D28: mwPly playback control (pause, stop,
// start from SJ / memory / file name) and status queries.
// Player fields are reached at their retail byte offsets.

// retail keeps fn_801E3684 out of line in mwPlyStartFname
#pragma auto_inline off

#pragma optimize_for_size off

typedef int s32;
typedef unsigned int u32;

#define I32AT(p, off) (*(s32*)((char*)(p) + (off)))
#define U32AT(p, off) (*(u32*)((char*)(p) + (off)))
#define S8AT(p, off) (*(signed char*)((char*)(p) + (off)))
#define PTRAT(p, off) (*(void**)((char*)(p) + (off)))

extern "C" {
void fn_801DF184(const char* fmt, ...);
void* fn_801E2EA8(void);
int fn_801E2AF8(int err);
int fn_801E2BBC(void);
void MWSFCRE_SetSupplySj(void* obj);
int fn_801E3D28(void* obj);
void fn_801E3D40(void* obj, int thr, int ctx);
void fn_801E3E7C(void* obj);
int fn_801D863C(void* dec, int a, int* out);
int fn_801D5FFC(void* dec, int sw);
int fn_801D63F8(void* dec);
int fn_801D5E28(void* dec);
int fn_801D61D8(void* dec);
int fn_801D66D4(void* dec);
int fn_801D97B8(void* dec, int* ncount, int* tscale);
int fn_801D895C(void* dec);
void fn_801E49D4(void* p, int v);
void fn_801E4B00(void* p);
void fn_801E4B8C(void* p);
void fn_801DF4AC(void* p);
void mwPlyLinkStm(void* obj, int v);
void fn_801A963C(void* h);
int fn_801E1628(void* obj);
void fn_801E48AC(void* obj);
void fn_801DE784(void* obj);
void fn_801DF8C4(void* obj);
int fn_801DF918(void* obj);
void fn_801DF8FC(void* obj);
void* fn_801AA508(void* buf, int size);
unsigned long strlen(const char*);
char* strcpy(char*, const char*);
char* strncpy(char*, const char*, unsigned long);
void fn_801DF610(void* obj, int a, int b);
void fn_801DF60C(void* obj, int a, int b);
int fn_801DEDF4(void* obj, int ch);
void fn_801DEE18(void* obj, int ch, int pan);
int fn_801DEE3C(void* obj);
void fn_801DEE60(void* obj, int vol);

extern const double lbl_801ED708;
extern char lbl_801ED6C0[];  // message table of the player functions
extern char lbl_801ED798[];
extern char lbl_801ED7C0[];
extern char lbl_801ED8B0[];
extern char lbl_801ED8E0[];
extern char lbl_801ED90C[];
extern char lbl_801ED93C[];
extern char lbl_801ED984[];
extern char lbl_801ED9B0[];
extern char lbl_801ED9DC[];
extern char lbl_801EDA08[];
extern char lbl_801EDA34[];
extern char lbl_801EDA60[];
extern char lbl_801EDA84[];

void fn_801E2EB4(void* obj);
void fn_801E2F10(void* obj, int sw);
void mwSfdStop(void* obj);
void fn_801E30F0(void* obj);
void fn_801E3178(void* obj, void* sj);
void fn_801E33FC(void* obj, void* buf, int size);
void fn_801E3684(void* obj, const char* fname, int a, int b);
void mwPlyStartFname(void* obj, const char* fname);
int fn_801E39C0(void* obj);
int mwPlySfdStart(void* obj);
int mwSfdGetOutPan(void* obj, int ch);
void mwSfdSetOutPan(void* obj, int ch, int pan);
int mwSfdGetOutVol(void* obj);
void mwSfdSetOutVol(void* obj, int vol);
void mwSfdGetTime(void* obj, int* ncount, int* tscale);
int mwSfdGetStat(void* obj);

static inline int mw_valid(void* obj) {
    return obj == 0 ? 0 : I32AT(obj, 4);
}

static inline void mw_pause(void* obj, int sw) {
    char* tbl = lbl_801ED6C0;
    if (fn_801E3D28(obj) == 0) {
        fn_801DF184(tbl + 0x84);
        return;
    }
    void* dec = PTRAT(obj, 0x40);
    if (S8AT(obj, 0x72) == 0 && sw == 0) {
        return;
    }
    if (fn_801E2BBC() == 1 && I32AT(obj, 0xC) == 1) {
        int v;
        if (fn_801D863C(dec, 6, &v) == 0) {
            if (v == 1) {
                fn_801E3E7C(obj);
            }
        } else {
            fn_801E3E7C(obj);
        }
    }
    if (fn_801D5FFC(dec, sw) != 0) {
        fn_801E2AF8(-0x136);
        const char* mode = tbl + 0xD4;
        if (sw == 1) {
            mode = tbl + 0xD0;
        }
        fn_801DF184(tbl + 0xAC, mode);
    }
    fn_801E49D4((char*)obj + 0x1EC, sw);
    S8AT(obj, 0x72) = sw;
}

// stops the decoder and its file stream
static inline void mw_stop_dec(void* obj, const char* msg) {
    void* dec = PTRAT(obj, 0x40);
    if (dec != 0) {
        fn_801E3E7C(obj);
        I32AT(obj, 8) = 0;
        if (fn_801D63F8(dec) != 0) {
            fn_801E2AF8(-0x134);
            fn_801DF184(msg);
        }
        fn_801E4B00((char*)obj + 0x1EC);
        if (PTRAT(obj, 0x44) != 0) {
            fn_801DF4AC(PTRAT(obj, 0x44));
        }
    }
}

static inline void mw_start(void* obj) {
    char* tbl = lbl_801ED6C0;
    fn_801E2EA8();
    if (PTRAT(obj, 0x40) != 0) {
        if (fn_801E1628(obj) != 0) {
            fn_801DF184(tbl + 0x14C);
            return;
        }
        fn_801E48AC(obj);
        fn_801DE784(obj);
        fn_801DF8C4(obj);
        if (fn_801DF918(obj) != 0) {
            fn_801DF184(tbl + 0x178);
            return;
        }
        fn_801DF8FC(obj);
    }
    I32AT(obj, 0x7C) = 0;
    I32AT(obj, 0x80) = 0;
    if (fn_801D5E28(PTRAT(obj, 0x40)) != 0) {
        fn_801E2AF8(-0x137);
        fn_801DF184(tbl + 0x1A4);
    }
    mw_pause(obj, S8AT(obj, 0x72));
    fn_801E49D4((char*)obj + 0x1EC, 1);
    fn_801E4B8C((char*)obj + 0x1EC);
    I32AT(obj, 0x84) = 0;
    S8AT(obj, 0x71) = 0;
    I32AT(obj, 8) = 1;
}

// buffering threshold: 80% of the input buffer size at +0x134
void fn_801E2EB4(void* obj) {
    s32 size = I32AT(obj, 0x134);
    fn_801E3D40(obj, (s32)(lbl_801ED708 * (double)size), size);
}

void fn_801E2F10(void* obj, int sw) {
    mw_pause(obj, sw);
}

void mwSfdStop(void* obj) {
    if (fn_801E3D28(obj) == 0) {
        fn_801DF184(lbl_801ED798);
        return;
    }
    mw_stop_dec(obj, lbl_801ED7C0);
    mwPlyLinkStm(obj, 0);
    I32AT(obj, 0x74) = 0;
    fn_801A963C(PTRAT(obj, 0x4C));
}

void fn_801E30F0(void* obj) {
    mw_stop_dec(obj, lbl_801ED7C0);
}

// start from a stream joint
void fn_801E3178(void* obj, void* sj) {
    char* tbl = lbl_801ED6C0;
    if (fn_801E3D28(obj) == 0) {
        fn_801DF184(tbl + 0x120);
        return;
    }
    mw_stop_dec(obj, tbl + 0x100);
    PTRAT(obj, 0x128) = sj;
    I32AT(obj, 0x13C) = 2;
    I32AT(obj, 0x140) = 0;
    I32AT(obj, 0x144) = 0;
    I32AT(obj, 0x148) = 0;
    mw_start(obj);
    MWSFCRE_SetSupplySj(obj);
}

// start from a memory image
void fn_801E33FC(void* obj, void* buf, int size) {
    char* tbl = lbl_801ED6C0;
    if (fn_801E3D28(obj) == 0) {
        fn_801DF184(tbl + 0x1C4);
        return;
    }
    mw_stop_dec(obj, tbl + 0x100);
    // destroy the old memory SJ: virtual call at vtable +0xc
    void* old = PTRAT(obj, 0x14C);
    ((void (*)(void*))U32AT(PTRAT(old, 0), 0xC))(old);
    PTRAT(obj, 0x14C) = fn_801AA508(buf, size);
    U32AT(obj, 0x128) = U32AT(obj, 0x14C);
    PTRAT(obj, 0x150) = buf;
    I32AT(obj, 0x154) = size;
    mw_start(obj);
    MWSFCRE_SetSupplySj(obj);
}

// start from a file, with a sector range
void fn_801E3684(void* obj, const char* fname, int ofs, int len) {
    char* tbl = lbl_801ED6C0;
    U32AT(obj, 0x128) = U32AT(obj, 0x12C);
    mw_stop_dec(obj, tbl + 0x100);
    mw_start(obj);
    if ((s32)strlen(fname) > I32AT(obj, 0x114)) {
        fn_801DF184(tbl + 0x28);
        strncpy((char*)PTRAT(obj, 0x110), fname, I32AT(obj, 0x114));
    } else {
        strcpy((char*)PTRAT(obj, 0x110), fname);
    }
    I32AT(obj, 0x11C) = 0;
    I32AT(obj, 0x120) = 0;
    I32AT(obj, 0x124) = 0xFFFFF;
    I32AT(obj, 0x118) = 1;
    fn_801DF610(obj, ofs, len);
    fn_801DF60C(obj, ofs, len);
}

void mwPlyStartFname(void* obj, const char* fname) {
    if (fn_801E3D28(obj) == 0) {
        fn_801DF184(lbl_801ED8B0);
    } else if (fname == 0) {
        fn_801DF184(lbl_801ED8E0);
    } else {
        fn_801E3684(obj, fname, 0, -1);
    }
}

int fn_801E39C0(void* obj) {
    int r = fn_801D61D8(PTRAT(obj, 0x40));
    switch (r) {
        case 1:
            return 1;
        case 0:
            return 0;
        default:
            fn_801DF184(lbl_801ED90C, r);
            return 0;
    }
}

int mwPlySfdStart(void* obj) {
    if (fn_801D66D4(PTRAT(obj, 0x40)) != 0) {
        fn_801E2AF8(-0x133);
        fn_801DF184(lbl_801ED93C);
        return -0x133;
    }
    return 0;
}

int mwSfdGetOutPan(void* obj, int ch) {
    if (mw_valid(obj) == 0) {
        fn_801DF184(lbl_801ED984);
        return 0;
    }
    return fn_801DEDF4(obj, ch);
}

void mwSfdSetOutPan(void* obj, int ch, int pan) {
    if (mw_valid(obj) == 0) {
        fn_801DF184(lbl_801ED9B0);
        return;
    }
    fn_801DEE18(obj, ch, pan);
}

int mwSfdGetOutVol(void* obj) {
    if (mw_valid(obj) == 0) {
        fn_801DF184(lbl_801ED9DC);
        return 0;
    }
    return fn_801DEE3C(obj);
}

void mwSfdSetOutVol(void* obj, int vol) {
    if (mw_valid(obj) == 0) {
        fn_801DF184(lbl_801EDA08);
        return;
    }
    fn_801DEE60(obj, vol);
}

void mwSfdGetTime(void* obj, int* ncount, int* tscale) {
    if (mw_valid(obj) == 0) {
        fn_801DF184(lbl_801EDA34);
        *ncount = 0;
        *tscale = 1;
        return;
    }
    if (fn_801D97B8(PTRAT(obj, 0x40), ncount, tscale) != 0) {
        fn_801E2AF8(-0x135);
        fn_801DF184(lbl_801EDA60);
        *ncount = 0;
        *tscale = 1;
    }
    if (*ncount < 0) {
        *ncount = 0;
        *tscale = 1;
    }
}

int mwSfdGetStat(void* obj) {
    if (mw_valid(obj) == 0) {
        fn_801E2AF8(-0xC);
        fn_801DF184(lbl_801EDA84);
        return 0;
    }
    int stat = I32AT(obj, 8);
    if (stat == 2) {
        int r = fn_801D895C(PTRAT(obj, 0x40));
        if (r == 4 || r == 6) {
            return 2;
        }
        int s = 1;
        if (r < 0) {
            s = 4;
        }
        return s;
    }
    return stat;
}
}
