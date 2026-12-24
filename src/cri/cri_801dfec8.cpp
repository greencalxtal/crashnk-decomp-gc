// main unit .text 0x801DFEC8-0x801E1628: CRI Sofdec (mwPly/MWSFCRE) helpers,
// the error-message logger, the SFD object destructor, the decoder slot
// allocator (fn_801E02F4) and the player/SFD creator (fn_801E05B8).
// Object fields are read at their retail byte offsets. Pointers stored in
// objects are kept as 32-bit words (the retail layout).
// The rounding constant 0.5 is the DOL double at 0x801ED280.

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;
typedef signed char s8;

#define U32AT(p, off) (*(u32*)((u8*)(p) + (off)))
#define S32AT(p, off) (*(s32*)((u8*)(p) + (off)))
#define S8AT(p, off) (*(s8*)((u8*)(p) + (off)))

#pragma optimize_for_size off

extern "C" {

void fn_801DF184(const char* fmt, ...);
void fn_801E2AF8(int);
void* fn_801E2EA8(void);
void* memset(void*, int, unsigned long);
void fn_801AF7CC(void);
void fn_801AF76C(void (*)(void*, const char*), int);
void fn_801CEF80(void*, int, void*);
void fn_801DE5BC(void*, int, s32*);  // reads r3-r5 only, writes A[7]
int fn_801D6750(void*);
void fn_801E30F0(void*);
void fn_801DF984(void*);
void fn_801DFE60(void*);
void fn_801A9A80(void*);
void fn_801DF560(void*);
void fn_801E471C(void*);
int fn_801DFA48(void*);
int fn_801DFEA0(int, int);
void* fn_801AAE04(void*, s32, s32);
void* fn_801AA508(s32, s32);
void* LSC_Create(void*);
void fn_801A9A78(u32, u32);
void fn_801D8778(void*, s32, s32);
void fn_801D56D0(void*, s32, s32);
void fn_801D55A8(void*, u32, s32, s32);
int fn_801E2BCC(void);
void* fn_801E1728(void*, void*);
s32 fn_801D85A0(void*, s32, void*, s32, s32, s32);
void* fn_801DF580(void*);
void fn_801E3F28(void*, s32);
void fn_801E3F20(void*, s32);
void fn_801E2EB4(void*);
void* fn_801DFE80(s32, s32, s32, s32);
void fn_801DFB24(void*, u32);
void* mwPlyCreate(void*);
int fn_801DF918(void*);
void fn_801DF8FC(void*);
extern char lbl_8022E500[];

// ---- local helpers -------------------------------------------------------

typedef void (*VFn)(void*);
typedef void* (*AllocFn)(void*, u32);
typedef void (*FreeFn)(void*, void*);

// virtual call through the vtable slot at +0xc, this = obj
static void mw_vcall_0c(u32 obj) {
    u32 vt = *(u32*)obj;
    VFn fn = (VFn)(*(u32*)(vt + 0xc));
    fn((void*)obj);
}

// allocator of the SFD context: ctx->+0x28(ctx->+0x30, size)
static void* mw_alloc(u32 size) {
    u8* c = (u8*)fn_801E2EA8();
    AllocFn fn = (AllocFn)U32AT(c, 0x28);
    return fn((void*)U32AT(c, 0x30), size);
}

// free through the SFD context: ctx->+0x2c(ctx->+0x30, ptr)
static void mw_free(u32 p) {
    u8* c = (u8*)fn_801E2EA8();
    FreeFn fn = (FreeFn)U32AT(c, 0x2C);
    fn((void*)U32AT(c, 0x30), (void*)p);
}

// frees the 32 slots at +0x16c (from the top), as retail does
static void mw_free_slots(u8* o) {
    for (s32 i = 0; i < 32; i++) {
        u32 off = 0x16C + 4 * (31 - i);
        u32 v = U32AT(o, off);
        if (v != 0) {
            if (U32AT(o, 0x158) == 0) {
                mw_free(v);
            }
            S32AT(o, 0x168) -= 1;
            U32AT(o, off) = 0;
        }
    }
}

// SFD object teardown (MWSFCRE_DestroySfd body, also the failure path of fn_801E05B8)
static void mw_sfd_destroy(u8* p) {
    fn_801E30F0(p);
    S32AT(p, 4) = 0;
    fn_801DF984(p);
    if (U32AT(p, 0xA8) != 0) fn_801DFE60((void*)U32AT(p, 0xA8));
    if (U32AT(p, 0x4C) != 0) fn_801A9A80((void*)U32AT(p, 0x4C));
    if (U32AT(p, 0x44) != 0) fn_801DF560((void*)U32AT(p, 0x44));
    if (U32AT(p, 0x12C) != 0) mw_vcall_0c(U32AT(p, 0x12C));
    if (U32AT(p, 0x14C) != 0) mw_vcall_0c(U32AT(p, 0x14C));
    if (U32AT(p, 0x40) != 0 && fn_801D6750((void*)U32AT(p, 0x40)) != 0) {
        fn_801E2AF8(-0x132);
        fn_801DF184("E20010703E MWSFCRE_DestroySfd: ");
    }
    fn_801E471C(p + 0x1EC);
    mw_free_slots(p);
    if (S32AT(p, 0x168) != 0) {
        fn_801DF184("E2053005: forgot free.");
    }
    memset(p, 0, 0x228);
    S32AT(p, 4) = 0;
    U32AT(p, 0) = (u32)lbl_8022E500;
}

// ---- functions ------------------------------------------------------------

// retail: r3 = r4, then the message goes to fn_801DF184
void fn_801DFEC8(void*, const char* msg) {
    fn_801DF184(msg);
}

void fn_801DFEF0(void) {
    fn_801AF7CC();
    fn_801AF76C(fn_801DFEC8, 0);
}

void fn_801DFF20(s32 a, s32 b, s32 c) {
    u8* ctx = (u8*)fn_801E2EA8();
    S32AT(ctx, 0x28) = a;
    S32AT(ctx, 0x2C) = b;
    S32AT(ctx, 0x30) = c;
}

// reads the header info of a movie buffer into out[0..7]
void mwPlyGetHdrInf(void* obj, s32 size, s32* out) {
    s32 A[8];          // sp+0x08..0x27, zeroed
    u8 info[0x4C];     // sp+0x28 up to the saved registers, filled by fn_801CEF80
    if (obj == 0 || out == 0) {
        fn_801DF184("E204161: mwPlyGetHdrInf(): NULL pointer");
        return;
    }
    if (size <= 0) {
        fn_801DF184("E204162: mwPlyGetHdrInf(): bufsize error");
        return;
    }
    memset(A, 0, 0x20);
    fn_801CEF80(obj, size, info);
    if (S8AT(info, 0) != 0 && S8AT(info, 1) != 0) {
        s32 r10;
        if (S32AT(info, 4) == 0) {
            r10 = (S32AT(info, 8) != 0 && S32AT(info, 0xC) == 0) ? 2 : 0;
        } else {
            r10 = (S32AT(info, 0xC) == 0) ? 3 : 1;
        }
        A[1] = r10;
        A[2] = S32AT(info, 0x14);
        A[3] = S32AT(info, 0x18);
        A[4] = S32AT(info, 0x20);
        A[5] = S32AT(info, 0x2C);
        A[6] = S8AT(info, 0x28);
        fn_801DE5BC(obj, size, A);
        if (A[1] != 0) {
            A[0] = ((s32)((u32)A[2] * (u32)A[3]) <= 0x65400) ? 1 : 0;
        } else {
            A[0] = 0;
        }
    }
    // the error path leaves A zeroed, so out[0] = 0 as retail does
    for (s32 i = 0; i < 8; i++) {
        out[i] = A[i];
    }
}

void MWSFCRE_DestroySfd(void* p) {
    if (p == 0) return;
    mw_sfd_destroy((u8*)p);
}

// Allocates the next decoder work block of size fn_801DFEA0(). Returns -1
// when no block could be made (blocks are freed), 0 otherwise.
int fn_801E02F4(void* objv) {
    u8* obj = (u8*)objv;
    s32 n = fn_801DFEA0(S32AT(obj, 0x14), S32AT(obj, 0x18));
    void* blk = 0;
    if (S32AT(obj, 0x168) >= 0x20) {
        fn_801DF184("E2053001 MWSFD_Malloc: cnt over.");
    } else if (n >= 0) {
        if (S32AT(obj, 0x158) == 0) {
            blk = mw_alloc((u32)n);
        } else if ((u32)(U32AT(obj, 0x164) + (u32)n) <= U32AT(obj, 0x15C)) {
            blk = (void*)U32AT(obj, 0x160);
            U32AT(obj, 0x160) += (u32)n;
            U32AT(obj, 0x164) += (u32)n;
        }
    }
    if (blk != 0) {
        u32 c = U32AT(obj, 0x168);
        U32AT(obj, 0x16C + 4 * c) = (u32)blk;
        U32AT(obj, 0x168) = c + 1;
    } else {
        fn_801DF184("E2053003: not enough work: sfx_wk");
        mw_free_slots(obj);
        return -1;
    }

    U32AT(obj, 0xAC) = (u32)blk;
    U32AT(obj, 0xB0) = (u32)n;
    if (fn_801DFA48(obj + 0xC) != 1) {
        S32AT(obj, 0xEC) = 0;
        S32AT(obj, 0xF0) = 0;
        return 0;
    }

    void* blk2 = 0;
    if (S32AT(obj, 0x168) >= 0x20) {
        fn_801DF184("E2053001 MWSFD_Malloc: cnt over.");
    } else if (S32AT(obj, 0x158) == 0) {
        blk2 = mw_alloc(0x20000);
    } else if ((u32)(U32AT(obj, 0x164) + 0x20000) <= U32AT(obj, 0x15C)) {
        blk2 = (void*)U32AT(obj, 0x160);
        U32AT(obj, 0x160) += 0x20000;
        U32AT(obj, 0x164) += 0x20000;
    }
    if (blk2 != 0) {
        u32 c = U32AT(obj, 0x168);
        U32AT(obj, 0x16C + 4 * c) = (u32)blk2;
        U32AT(obj, 0x168) = c + 1;
    } else {
        fn_801DF184("E2053004: not enough work: ainfsj_buf");
        mw_free_slots(obj);
        return -1;
    }
    U32AT(obj, 0xEC) = (u32)blk2;
    U32AT(obj, 0xF0) = 0x20000;
    return 0;
}

// Creates an SFD player object for the info block arg; returns the object or 0.
void* fn_801E05B8(void* argv) {
    u8* arg = (u8*)argv;
    if (arg == 0) {
        fn_801DF184("E1122612 mwPlyCreateSofdec : cprm is NULL.");
        return 0;
    }
    s32 type = S32AT(arg, 0x24);
    if (type != 0 && type != 3) {
        fn_801DF184("E3012102: Buffer format is invalid.");
        return 0;
    }

    u8* ctx = (u8*)fn_801E2EA8();
    u8* base = 0;
    s32 slot;
    for (slot = 0; slot < 8; slot++) {
        base = ctx + 0x68 + slot * 0x228;
        if (S32AT(base, 4) == 0) break;
    }
    if (slot == 8) {
        fn_801E2AF8(-0xb);
        fn_801DF184("W2000 mwPlyCreateSofdec:can't create handle");
        return 0;
    }
    if (S32AT(arg, 0x18) == 0 && (S32AT(ctx, 0x28) == 0 || S32AT(ctx, 0x2C) == 0)) {
        fn_801DF184("E2053006 mwPlyCreateSofdec: Didn't set malloc/free func.");
        return 0;
    }

    memset(base, 0, 0x228);
    S32AT(base, 0x158) = S32AT(arg, 0x18);
    S32AT(base, 0x15C) = S32AT(arg, 0x1C);
    S32AT(base, 0x160) = S32AT(arg, 0x18);
    S32AT(base, 0x164) = 0;
    S32AT(base, 0x168) = 0;
    for (s32 i = 0; i < 32; i++) {
        S32AT(base, 0x16C + 4 * i) = 0;
    }

    void* dec = fn_801E1728(base, arg);
    U32AT(base, 0x40) = (u32)dec;
    if (dec == 0) {
        fn_801DF184("E2012 mwPlyCreate:can't create SFD");
        mw_sfd_destroy(base);
        return 0;
    }

    u8* d4 = (u8*)U32AT(base, 0xD4);
    if (d4 == 0) {
        fn_801DF184("E02120501: Internal Error: mwsfcre_AttachPicUsrBuf().");
    } else {
        s32 w1c = S32AT(base, 0x1C);
        s32 r25 = S32AT(d4, 8);
        if (S32AT(d4, 4) < (s32)((u32)(w1c + 3) * (u32)r25)) {
            fn_801DF184("E02120502: mwsfcre_AttachPicUsrBuf(): usrdatbuf is short.");
        } else if (fn_801E2BCC() == 1) {
            fn_801D55A8(dec, U32AT(d4, 0), w1c + 3, r25);
        }
    }

    s32 w14 = S32AT(arg, 0x14);
    s32 w = (w14 > 0) ? w14 : 1;
    s32 r27 = w * ((S32AT(arg, 4) / 8) / 2048 * 2048);

    // rate setup on the decoder
    void* o = dec;
    s32 w23 = S32AT(ctx, 0xC);
    s32 w25 = S32AT(ctx, 8);
    fn_801D8778(o, 8, 0);
    fn_801D8778(o, 1, 1);
    fn_801D8778(o, 0, 0);
    fn_801D8778(o, 0x17, 4);
    s32 v = (s32)((u32)w25 * (u32)w23 * 1000u);
    double f3 = (double)v + 0.5;
    s32 n = (s32)f3;
    if ((double)n > f3) n -= 1;
    fn_801D8778(o, 0x2D, n);
    fn_801D8778(o, 0x2C, n);
    fn_801D8778(o, 0x2A, n);
    fn_801D8778(o, 0xF, 2);
    fn_801D8778(o, 0x33, 0);
    fn_801D8778(o, 0xE, 0);
    fn_801D8778(o, 0x1C, 0);
    fn_801D56D0(o, 5, 0);

    void* sj = fn_801AAE04((void*)U32AT(base, 0x130), S32AT(base, 0x134), S32AT(base, 0x138));
    U32AT(base, 0x12C) = (u32)sj;
    if (sj == 0) {
        fn_801DF184("E2013 mwPlyCreate:can't create SJ");
        mw_sfd_destroy(base);
        return 0;
    }
    void* sf = fn_801AA508(0, 0);
    U32AT(base, 0x14C) = (u32)sf;
    if (sf == 0) {
        fn_801DF184("E2020 mwPlyCreate:can't create SJ");
        mw_sfd_destroy(base);
        return 0;
    }

    U32AT(base, 0) = (u32)lbl_8022E500;
    for (s32 k = 0; k < 6; k++) {
        U32AT(base, 0xC + 8 * k) = U32AT(arg, 8 * k);
        U32AT(base, 0x10 + 8 * k) = U32AT(arg, 4 + 8 * k);
    }
    U32AT(base, 0x3C) = 1;
    S32AT(base, 0x58) = r27;
    S32AT(base, 0x68) = 0;
    S32AT(base, 0x8) = 0;
    U32AT(base, 0x50) = U32AT(arg, 0x20);
    s32 ok = fn_801D85A0(dec, 3, base + 0x48, 1, S32AT(arg, 0x2C), S32AT(arg, 0x28));
    if (ok != 0) {
        S32AT(base, 0x48) = 0;
    }
    S32AT(base, 0x6C) = 1;
    S8AT(base, 0x70) = 0;
    S8AT(base, 0x71) = 0;
    S8AT(base, 0x72) = 0;
    S8AT(base, 0x73) = 0;
    S32AT(base, 0x5C) = 0;
    fn_801E3F28(base, 0);
    fn_801E3F20(base, 0);
    S32AT(base, 0x54) = 0;
    S32AT(base, 0x84) = 0;
    U32AT(base, 0x44) = (u32)fn_801DF580((void*)U32AT(base, 0x12C));
    if (U32AT(base, 0x44) == 0) {
        mw_sfd_destroy(base);
        return 0;
    }

    fn_801E2EB4(base);
    U32AT(base, 0x4C) = (u32)LSC_Create((void*)U32AT(base, 0x12C));
    S32AT(base, 0x74) = 0;
    fn_801A9A78(U32AT(base, 0x4C), U32AT(base, 0x44));
    if (fn_801E02F4(base) == -1) {
        mw_sfd_destroy(base);
        return 0;
    }

    void* sfx = fn_801DFE80(S32AT(base, 0xAC), S32AT(base, 0xB0), S32AT(arg, 8), S32AT(arg, 0xC));
    if (sfx == 0) {
        fn_801DF184("E201185: can't create SfxHn");
        mw_sfd_destroy(base);
        return 0;
    }
    U32AT(base, 0xA8) = (u32)sfx;
    fn_801DFB24(base, U32AT(base, 0x2C));
    U32AT(base, 0xE8) = (u32)mwPlyCreate(base);
    if (fn_801DF918(base) != 0) {
        fn_801DF184("E201212 mwPlyCreate: can't set AddInfSJ");
        mw_sfd_destroy(base);
        return 0;
    }
    fn_801DF8FC(base);
    S32AT(base, 4) = 1;
    return base;
}

}  // extern "C"
