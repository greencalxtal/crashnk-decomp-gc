// cri unit .text 0x801E242C-0x801E2EA8: Sofdec work-area allocator, SJ supply
// setup, work size calculation, error callback and library init/finish.
// Object and work fields are read at their retail byte offsets; pointers in
// them are 32-bit words.


#pragma optimize_for_size off

typedef int s32;
typedef unsigned int u32;

#define I32AT(p, off) (*(s32*)((char*)(p) + (off)))
#define U32AT(p, off) (*(u32*)((char*)(p) + (off)))
#define F32AT(p, off) (*(float*)((char*)(p) + (off)))

extern "C" {
void fn_801DF184(const char* fmt, ...);
void* fn_801E2EA8(void);
void* memset(void*, int, unsigned long);
int sprintf(char*, const char*, ...);
int fn_801D6228(void* dec, void* cfg);
int fn_801DFEA0(int w, int h);
int fn_801DFA48(void* p);
void* mwPlyGetSfdHn(void* obj);
void MWSFCRE_DestroySfd(void* p);
void fn_801DF3B0(void);
void fn_801DF2E8(void);
void fn_801DF34C(void);
void fn_801DFEA8(void);
void fn_801A9CE4(void);
void fn_801CFCF4(void);
void fn_80198214(void);
void fn_801DF5F8(void);
void fn_801AB078(void);
void fn_801AA630(void);
void fn_801AAF9C(void);
void fn_801DF428(void);
void fn_801DF448(void);
void fn_801982A4(void);
void fn_801AAFEC(void);
void fn_801AA678(void);
void fn_801AB0C0(void);
int fn_801DF600(void);
void fn_801E3F30(int);
int fn_801CFEDC(void* self, int code);
int fn_801CFDBC(void* s);
int fn_801CFB30(void* self, void* cb, void* ctx);
void fn_801E3D88(void* obj, int a, int b);
void fn_801A9D88(void);
void fn_801A93F8(void* cb, int ctx);
void fn_801DFEF0(void);
void fn_801DF3E0(int a, void* cb, int ctx);
void fn_801DF318(void* cb, int ctx);
void fn_801DF37C(void* cb, int ctx);
void fn_801E4384(void);
void fn_801E4290(void);
void fn_801E4230(void);

extern char lbl_801ED034[];
extern char lbl_801ED3C4[];
extern char lbl_801ED45C[];
extern char lbl_801ED480[];
extern char lbl_801ED4B0[];  // version string, then the message table of this file
extern char lbl_80294890[];  // +0 refcount, +8 handle, +0xc object, +0x10 text, +0x90 codes
extern char lbl_80294964[];  // library work area (0x11a8 bytes)
extern int lbl_80295B14;

typedef void* (*AllocFn)(void*, u32);
typedef struct {
    s32 a;
    s32 b;
} Pair;

int MWSFD_Malloc(void* obj, void* prm, void** out);
void MWSFCRE_SetSupplySj(void* obj);
int mwPlyCalcWorkCprmSfd(void* cprm);
int MwsfdCrePrm(void* cprm);
void fn_801E29B0(void* obj, int code);
int fn_801E2AF8(int err);
void fn_801E2B18(void);
int fn_801E2BBC(void);
int fn_801E2BCC(void);
void fn_801E2BDC(void* prm);
void fn_801E2E80(void* ctx, const char* msg);

// bytes of one picture buffer: luma rows padded to 32, two chroma planes
static inline s32 mw_frame_size(s32 width, s32 height) {
    s32 w = (width + 15) / 16 * 16;
    s32 h = (height + 15) / 16 * 16;
    return h * ((w + 31) / 32 * 32) + (h / 2) * ((w / 2 + 31) / 32 * 32) * 2 + 0x20;
}

// block from the user work area or the user allocator, recorded in obj+0x16c
static inline void* mw_malloc(void* obj, s32 size) {
    void* blk;
    if (I32AT(obj, 0x168) >= 32) {
        fn_801DF184(lbl_801ED034);
        return 0;
    }
    if (size < 0) {
        return 0;
    }
    if (U32AT(obj, 0x158) != 0) {
        if (U32AT(obj, 0x164) + size > U32AT(obj, 0x15C)) {
            blk = 0;
        } else {
            blk = (void*)U32AT(obj, 0x160);
            I32AT(obj, 0x160) += size;
            I32AT(obj, 0x164) += size;
        }
    } else {
        void* ctx = fn_801E2EA8();
        blk = ((AllocFn)U32AT(ctx, 0x28))((void*)U32AT(ctx, 0x30), size);
    }
    if (blk != 0) {
        U32AT(obj, 0x16C + 4 * I32AT(obj, 0x168)) = (u32)blk;
        I32AT(obj, 0x168) += 1;
    }
    return blk;
}

// allocates the two picture buffers of size prm+8 x prm+0xc; -1 on failure
int MWSFD_Malloc(void* obj, void* prm, void** out) {
    s32 result = 0;
    s32 size = mw_frame_size(I32AT(prm, 8), I32AT(prm, 0xC));
    out[0] = mw_malloc(obj, size);
    out[1] = mw_malloc(obj, size);
    if (out[0] == 0 || out[1] == 0) {
        result = -1;
    }
    return result;
}

// hands the current input SJ and its buffer description to the decoder
void MWSFCRE_SetSupplySj(void* obj) {
    u32 sj = U32AT(obj, 0x128);
    void* dec = (void*)U32AT(obj, 0x40);
    u32 cfg[6];
    if (sj == 0) {
        return;
    }
    if (sj == U32AT(obj, 0x14C)) {
        cfg[0] = 1;
        cfg[1] = sj;
        cfg[2] = U32AT(obj, 0x150);
        cfg[3] = U32AT(obj, 0x154);
        cfg[4] = 0;
        cfg[5] = 0;
    } else if (sj == U32AT(obj, 0x12C)) {
        cfg[0] = 0;
        cfg[1] = sj;
        cfg[2] = U32AT(obj, 0x130);
        cfg[3] = U32AT(obj, 0x134);
        cfg[4] = U32AT(obj, 0x138);
        cfg[5] = 0;
    } else {
        cfg[0] = U32AT(obj, 0x13C);
        cfg[1] = sj;
        cfg[2] = U32AT(obj, 0x140);
        cfg[3] = U32AT(obj, 0x144);
        cfg[4] = U32AT(obj, 0x148);
        cfg[5] = 0;
    }
    if (fn_801D6228(dec, cfg) != 0) {
        fn_801E2AF8(-0x138);
        fn_801DF184(lbl_801ED45C);
    }
}

int mwPlyCalcWorkCprmSfd(void* cprm) {
    s32 work;
    s32 sfx;
    if (cprm == 0) {
        fn_801DF184(lbl_801ED480);
        return 0;
    }
    work = MwsfdCrePrm(cprm);
    sfx = fn_801DFEA0(I32AT(cprm, 8), I32AT(cprm, 0xC));
    if (fn_801DFA48(cprm) == 1) {
        sfx += 0x20000;
    }
    return work + sfx;
}

// work bytes for a creation parameter block: +0 type, +4 bit rate, +8 width,
// +0xc height, +0x10 frame count of the pool, +0x14 seconds, +0x24 format
int MwsfdCrePrm(void* cprm) {
    s32 n = I32AT(cprm, 0x14);
    s32 type = I32AT(cprm, 0);
    s32 rate = I32AT(cprm, 4);
    s32 r29, r23, r28, r27, r26, stream;
    if (n <= 0) {
        n = 1;
    }
    if (type == 2) {
        stream = n * (rate / 8 / 2048 * 2048);
        r29 = 0;
        r23 = 0;
        r28 = 0;
        r27 = 0;
        r26 = 0;
    } else if (type == 3) {
        s32 unit = rate / 8 / 2048 * 2048;
        r29 = 0;
        r28 = 0;
        r27 = 0;
        r26 = 0;
        stream = n * unit;
        r23 = unit / 2 + 0x800;
    } else {
        s32 unit = rate / 8 / 2048 * 2048;
        r29 = 0;
        r26 = 0xC1C0;
        r28 = 0x5DCC;
        r27 = 0x5F0C;
        stream = n * unit;
        r23 = unit / 2 + 0x800;
    }
    s32 fmt = I32AT(cprm, 0x24);
    s32 frames = I32AT(cprm, 0x10);
    s32 width = I32AT(cprm, 8);
    s32 height = I32AT(cprm, 0xC);
    if (fmt >= 4 || fmt < 0) {
        fn_801DF184(lbl_801ED3C4);
    }
    s32 size = mw_frame_size(width, height);
    s32 base = r23 + r28 + 0x20 + stream + 0x840;
    return r29 + (base + size * 2 + frames * size + r27 + r26 + 0x4800);
}

// error callback: remembers the codes and logs a message for each
void fn_801E29B0(void* obj, int code) {
    char* g = lbl_80294890;
    char* tbl = lbl_801ED4B0;
    if (obj != 0) {
        void* hn = mwPlyGetSfdHn(obj);
        U32AT(g, 0xC) = (u32)obj;
        U32AT(g, 8) = (u32)hn;
    } else {
        U32AT(g, 0xC) = 0;
        U32AT(g, 8) = 0;
    }
    if (code != 0) {
        s32 n = I32AT(g, 0x90);
        I32AT(g, 0x94 + 4 * n) = code;
        if (n < 15) {
            I32AT(g, 0x90) = n + 1;
        }
    }
    switch (code) {
        case -3:
        case -2:
            sprintf(g + 0x10, tbl + 0x9C, code);
            break;
        case (int)0xFF000F17:
        case (int)0xFF000F18:
            sprintf(g + 0x10, tbl + 0xB0, code);
            break;
        case (int)0xFF000F1C:
            sprintf(g + 0x10, tbl + 0xE4, code);
            break;
        default:
            sprintf(g + 0x10, tbl + 0x140, code);
            break;
    }
    fn_801DF184(g + 0x10);
}

// records the last error code and returns it
int fn_801E2AF8(int err) {
    I32AT(lbl_80294964, 0x64) = err;
    return err == 0 ? 0 : err;
}

// library finish: the last reference destroys the live handles
void fn_801E2B18(void) {
    char* work = lbl_80294964;
    if (--I32AT(lbl_80294890, 0) != 0) {
        return;
    }
    for (s32 i = 0; i < 8; i++) {
        char* hn = work + 0x68 + i * 0x228;
        if (I32AT(hn, 4) == 1) {
            MWSFCRE_DestroySfd(hn);
        }
    }
    fn_801DF3B0();
    fn_801DF2E8();
    fn_801DF34C();
    fn_801DFEA8();
    fn_801A9CE4();
    fn_801CFCF4();
    fn_80198214();
    fn_801DF5F8();
    fn_801AB078();
    fn_801AA630();
    fn_801AAF9C();
    fn_801DF428();
}

int fn_801E2BBC(void) {
    return I32AT(lbl_80294964, 0x3C);
}

int fn_801E2BCC(void) {
    return I32AT(lbl_80294964, 0x38);
}

static inline void mw_copy_prm(char* work, void* prm) {
    if (prm != 0) {
        F32AT(work, 4) = F32AT(prm, 0);
        I32AT(work, 8) = I32AT(prm, 4);
        I32AT(work, 0xC) = I32AT(prm, 8);
        I32AT(work, 0x10) = I32AT(prm, 0xC);
    } else {
        F32AT(work, 4) = F32AT(lbl_801ED4B0, 0x18C);
        I32AT(work, 8) = 1;
        I32AT(work, 0xC) = 1;
        I32AT(work, 0x10) = 0;
    }
}

static inline int mw_start_libs(Pair* v) {
    if (fn_801CFEDC(lbl_801ED4B0 + 0x150, 0x29D8) != 1) {
        fn_801DF184(lbl_801ED4B0 + 0x158);
        return -1;
    }
    if (fn_801CFDBC(v) != 0) {
        I32AT(lbl_80294890 + 0xD4, 0x64) = -0x12D;
        return -0x12D;
    }
    if (fn_801CFB30(0, (void*)fn_801E29B0, 0) != 0) {
        I32AT(lbl_80294890 + 0xD4, 0x64) = -0x12F;
        return -0x12F;
    }
    return 0;
}

// library init; prm: +0 display refresh rate (float), +4, +8, +0xc options
void fn_801E2BDC(void* prm) {
    char* tbl = lbl_801ED4B0;
    char* g = lbl_80294890;
    if (prm == 0) {
        fn_801DF184(tbl + 0x190);
        return;
    }
    U32AT(g, 0x127C) = (u32)tbl;
    fn_801DF448();
    I32AT(prm, 8) = I32AT(prm, 8) - 2;
    if (I32AT(prm, 8) < 0) {
        I32AT(prm, 8) = 0;
    }
    if (I32AT(g, 0) == 0) {
        fn_801982A4();
        fn_801AAFEC();
        fn_801AA678();
        fn_801AB0C0();
        if (fn_801DF600() != 0) {
            I32AT(g + 0xD4, 0x64) = -0x65;
            fn_801DF184(tbl + 0x1B8);
        }
        char* work = g + 0xD4;
        memset(work, 0, 0x11A8);
        fn_801E3F30(0);
        I32AT(work, 0x58) = 0;
        mw_copy_prm(work, prm);
        I32AT(work, 0x38) = 1;
        I32AT(work, 0x3C) = 1;
        lbl_80295B14 = 0;
        Pair v = *(Pair*)(tbl + 0x90);
        v.b = (s32)(*(double*)(tbl + 0x1E0) + F32AT(tbl, 0x1E8) * F32AT(prm, 0));
        if (mw_start_libs(&v) != 0) {
            fn_801DF184(tbl + 0x1EC);
        }
        I32AT(g, 4) = 1;
        fn_801E3D88(0, 0x1B, (s32)F32AT(prm, 0));
        fn_801E3D88(0, 7, 1);
        fn_801A9D88();
        fn_801A93F8((void*)fn_801E2E80, 0);
        fn_801DFEF0();
        fn_801DF3E0(2, (void*)fn_801E4384, 0);
        fn_801DF318((void*)fn_801E4290, 0);
        fn_801DF37C((void*)fn_801E4230, 0);
    }
    I32AT(g, 0) += 1;
}

void fn_801E2E80(void*, const char* msg) {
    fn_801DF184(msg);
}
}
