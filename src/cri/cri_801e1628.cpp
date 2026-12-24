// cri unit .text 0x801E1628-0x801E242C: CRI Sofdec movie-player setup. Two
// functions: fn_801E1628 (per-frame request step) and fn_801E1728 (the work
// buffer planner that carves player memory out of the arena or the allocator
// handle at fn_801E2EA8). Object fields are read at their retail byte
// offsets. Pointers stored in objects are kept as 32-bit words.
// The stack frame of fn_801E1728 is a byte array so that its overlapping
// stores (the parameter block at sp+0x50..0x90) keep the retail layout.
// shortcut: frame array is 0x98 bytes; retail spills saved GPRs above 0x98,
// upgrade if the plane array ever needs more than 16 entries.

typedef unsigned int u32;
typedef int s32;
typedef unsigned char u8;

#define U32AT(p, off) (*(u32*)((u8*)(p) + (off)))
#define S32AT(p, off) (*(s32*)((u8*)(p) + (off)))

#pragma optimize_for_size off

extern "C" {

extern char lbl_801ECFC8[];
extern char lbl_8022E500[];
extern char lbl_80294868[];

void fn_801DF184(const char* fmt, ...);
void fn_801E2AF8(int);
void* fn_801E2EA8(void);
int fn_801E2BCC(void);
s32 MWSFD_Malloc(void* self, void* req, void* out);
s32 fn_801D63F8(void*);
s32 fn_801CFB30(void*, void (*)(void), void*);
void fn_801E29B0(void);
void fn_801D55A8(void*, u32, s32, s32);
void fn_801D5804(void*, void*, void*, s32, s32, s32);
u32 fn_801D6D94(void*, s32);
void fn_801CC5D0(void*);

}

extern "C" {

typedef void* (*CriAllocFn)(void* ctx, s32 size);

// Arena or allocator-handle allocation with slot bookkeeping at 0x16C.
static void* cri_alloc(u8* self, s32 size) {
    void* p;
    void* h;
    if (S32AT(self, 0x168) >= 0x20) {
        fn_801DF184(lbl_801ECFC8 + 0x6C);
        return 0;
    }
    if (size < 0) {
        return 0;
    }
    if (U32AT(self, 0x158) != 0) {
        if ((u32)U32AT(self, 0x164) + (u32)size > U32AT(self, 0x15C)) {
            return 0;
        }
        p = (void*)U32AT(self, 0x160);
        U32AT(self, 0x160) = (u32)p + (u32)size;
        U32AT(self, 0x164) = U32AT(self, 0x164) + (u32)size;
    } else {
        h = fn_801E2EA8();
        p = ((CriAllocFn)*(void**)((u8*)h + 0x28))(*(void**)((u8*)h + 0x30), size);
    }
    if (p != 0) {
        U32AT(self, 0x16C + S32AT(self, 0x168) * 4) = (u32)p;
        S32AT(self, 0x168) = S32AT(self, 0x168) + 1;
    }
    return p;
}

s32 fn_801E1628(u8* self) {
    u8* obj = (u8*)U32AT(self, 0x40);
    u8* p;
    s32 n;
    s32 h;
    u32 ptr;

    if (fn_801D63F8(obj) != 0) {
        fn_801DF184(lbl_801ECFC8 + 0x358);
        return -1;
    }
    if (fn_801CFB30(obj, fn_801E29B0, self) != 0) {
        fn_801E2AF8(-0x12F);
        fn_801DF184(lbl_801ECFC8 + 0x38C);
        return -1;
    }
    p = (u8*)U32AT(self, 0xD4);
    if (p == 0) {
        fn_801DF184(lbl_801ECFC8 + 0x244);
    } else {
        n = S32AT(self, 0x1C);
        h = S32AT(p, 0x8);
        ptr = U32AT(p, 0x0);
        if (S32AT(p, 0x4) < (n + 3) * h) {
            fn_801DF184(lbl_801ECFC8 + 0x27C);
        } else if (fn_801E2BCC() == 1) {
            fn_801D55A8(obj, ptr, n + 3, h);
        }
    }
    return 0;
}

s32 fn_801E1728(u8* self, u8* req) {
    u8 fr[0x98];
    u8* tbl = (u8*)lbl_8022E500;
    u8* st = (u8*)lbl_80294868;
    s32 kind = S32AT(req, 0x0);
    s32 cntw = S32AT(req, 0x14);
    s32 sz = S32AT(req, 0x4);
    s32 W = S32AT(req, 0x8);
    s32 H = S32AT(req, 0xC);
    s32 N = S32AT(req, 0x10);
    s32 fmt;
    s32 q;
    s32 A;
    s32 Bh;
    s32 t1;
    s32 t2;
    s32 Y;
    s32 Z;
    s32 S20;
    s32 P;
    s32 r9;
    s32 st18;
    s32 d;
    s32 base;
    s32 i;
    s32 bad;
    s32 r14;
    void* p28;
    void* p27;
    void* p25;
    void* p24;
    void* p23;
    void* p22;
    void* p20;
    void* p21;
    void* pl;
    u8* hdl;
    u32 slot;
    s32 off;

    if (cntw <= 0) {
        cntw = 1;
    }

    // Kind-dependent plane table in the global block.
    q = (sz / 8) / 2048;
    if (kind == 2) {
        S32AT(st, 0x18) = 0;
        S32AT(st, 0x14) = 0;
        S32AT(st, 0x10) = 0;
        S32AT(st, 0x0) = 0;
        S32AT(st, 0x4) = 0;
        S32AT(st, 0x1C) = (s32)((u32)cntw * ((u32)q << 11));
    } else if (kind == 3) {
        S32AT(st, 0x18) = 0;
        S32AT(st, 0x10) = 0;
        S32AT(st, 0x0) = 0;
        S32AT(st, 0x4) = 0;
        S32AT(st, 0x1C) = (s32)((u32)cntw * ((u32)q << 11));
        S32AT(st, 0x14) = (((s32)(((u32)q >> 20) & 1) + (s32)((u32)q << 11)) >> 1) + 0x800;
    } else {
        S32AT(st, 0x18) = 0;
        S32AT(st, 0x10) = 0x5DCC;
        S32AT(st, 0x1C) = (s32)((u32)cntw * ((u32)q << 11));
        S32AT(st, 0x14) = (((s32)(((u32)q >> 20) & 1) + (s32)((u32)q << 11)) >> 1) + 0x800;
        S32AT(st, 0x0) = 0x5F0C;
        S32AT(st, 0x4) = 0xC1C0;
    }

    fmt = S32AT(req, 0x24);
    if (fmt >= 4 || fmt < 0) {
        fn_801DF184(lbl_801ECFC8 + 0x3FC);
    }

    // Plane sizes: A is the rounded width, Bh the rounded height.
    A = ((W + 15) / 16) * 16;
    Bh = ((H + 15) / 16) * 16;
    t1 = ((A + 31) / 32) * 32;
    t2 = (((A >> 1) + 31) / 32) * 32;
    Y = ((Bh >> 1) * t2) * 2;
    Z = (s32)((u32)Bh * (u32)t1) + (Y + 0x20);
    S20 = S32AT(st, 0x18) + (S32AT(st, 0x14) + S32AT(st, 0x10) + 0x20);
    S32AT(st, 0x8) = (s32)((u32)N * (u32)Z);
    S32AT(st, 0xC) = (s32)((u32)Z * 2);

    p28 = cri_alloc(self, S20);
    p27 = cri_alloc(self, S32AT(st, 0x1C) + 0x40);

    r14 = MWSFD_Malloc(self, req, fr + 0x8);

    fmt = S32AT(req, 0x24);
    if (fmt >= 4 || fmt < 0) {
        fn_801DF184(lbl_801ECFC8 + 0x3FC);
    }

    bad = 0;
    for (i = 0; i < N; i++) {
        pl = cri_alloc(self, Z);
        U32AT(fr + 0x10, i * 4) = (u32)pl;
        if (U32AT(fr + 0x10, i * 4) == 0) {
            bad = -1;
        }
    }

    p25 = cri_alloc(self, S32AT(st, 0x0));
    p24 = cri_alloc(self, S32AT(st, 0x4));
    p23 = cri_alloc(self, 0x800);
    p22 = cri_alloc(self, 0x4000);
    p21 = cri_alloc(self, 0x700);
    p20 = cri_alloc(self, 0x100);

    if (p28 != 0 && p27 != 0 && r14 == 0 && bad == 0 && p25 != 0 && p24 != 0 &&
        p23 != 0 && p22 != 0 && p20 != 0 && p21 != 0) {
        // Success: fill the player block at tbl+0x110 and the object fields.
        P = (((W / 2) + 31) / 32) * 32;
        U32AT(tbl + 0x110, 0x0) = (u32)P;
        U32AT(tbl + 0x110, 0x8) = (u32)W;
        U32AT(tbl + 0x110, 0xC) = (u32)H;
        U32AT(tbl + 0x110, 0x4) = (u32)(H / 2);
        U32AT(tbl + 0x110, 0x10) = 0;
        U32AT(tbl + 0x110, 0x14) = (u32)W;
        U32AT(tbl + 0x110, 0x18) = (u32)H;
        U32AT(tbl + 0x110, 0x1C) = (u32)N;
        U32AT(tbl + 0x110, 0x20) = 0;
        U32AT(tbl + 0x134, 0x8) = (u32)p25;
        U32AT(tbl + 0x134, 0x18) = (u32)p24;
        U32AT(st, 0x20) = ((u32)p27 + 0x3F) & ~0x3FU;

        // Copy 17 words of the kind's template into the parameter block.
        if (kind == 2) {
            base = 0x84;
        } else if (kind == 3) {
            base = 0xC8;
        } else if (kind == 1) {
            base = 0x40;
        } else {
            base = -1;
        }
        if (base >= 0) {
            for (i = 0; i < 17; i++) {
                U32AT(fr + 0x50, i * 4) = U32AT(tbl + base + 4, i * 4);
            }
            U32AT(self, 0x130) = U32AT(st, 0x20);
            U32AT(self, 0x134) = (u32)S32AT(st, 0x1C) - 0x800;
            U32AT(self, 0x138) = 0x800;
        }

        // Round st+0x18 down to a multiple of tbl+0x150.
        st18 = S32AT(st, 0x18);
        d = S32AT(tbl, 0x150);
        U32AT(fr, 0x78) = (u32)d;
        if (st18 != 0) {
            S32AT(st, 0x18) = (s32)((u32)(st18 / d) * (u32)d);
        }

        fmt = S32AT(req, 0x24);
        if (fmt == 0) {
            r9 = 3;
        } else if (fmt == 1) {
            r9 = 1;
        } else if (fmt == 2) {
            r9 = 2;
        } else if (fmt == 3) {
            r9 = 3;
        } else {
            fn_801DF184(lbl_801ECFC8 + 0x3FC);
            r9 = 3;
        }

        U32AT(fr, 0x60) = (u32)S32AT(st, 0x10);
        U32AT(fr, 0x54) = (u32)p28;
        U32AT(fr, 0x58) = (u32)S32AT(st, 0x18);
        U32AT(fr, 0x5C) = (u32)S32AT(st, 0x14);
        U32AT(fr, 0x7C) = (u32)N;
        U32AT(fr, 0x80) = (u32)W;
        U32AT(fr, 0x84) = (u32)H;
        U32AT(fr, 0x88) = (u32)r9;
        U32AT(fr, 0x8C) = (u32)p22;
        U32AT(fr, 0x90) = 0x4000;
        fn_801D5804(tbl + 0x110, fr + 0x8, fr + 0x10, 0x4000, S32AT(st, 0x14), S32AT(st, 0x18));

        if (kind == 1) {
            fn_801CC5D0(tbl + 0x134);
        }

        r14 = (s32)fn_801D6D94(fr + 0x50, 0);
        if (r14 == 0) {
            fn_801E2AF8(-0x131);
            fn_801DF184(lbl_801ECFC8 + 0x440);
            return 0;
        }
        if (fn_801CFB30((void*)r14, fn_801E29B0, self) != 0) {
            fn_801E2AF8(-0x12F);
            fn_801DF184(lbl_801ECFC8 + 0x46C);
            return 0;
        }
        U32AT(self, 0x110) = (u32)p20;
        U32AT(self, 0x114) = 0x100;
        U32AT(self, 0xDC) = 0x40;
        U32AT(self, 0xE0) = 0;
        U32AT(self, 0xE4) = 0;
        U32AT(self, 0xBC) = (u32)p23 + 0x40;
        U32AT(self, 0xC0) = 0x7C0;
        U32AT(self, 0xC4) = 0x40;
        U32AT(self, 0xD8) = (u32)p23;
        U32AT(self, 0xD4) = (u32)(self + 0xBC);
        return r14;
    }

    // Failure: release every slot (vtable free unless arena) and return 0.
    fn_801DF184(lbl_801ECFC8 + 0x424);
    for (i = 0; i < 32; i++) {
        off = 0x16C + (31 - i) * 4;
        slot = U32AT(self, off);
        if (slot != 0) {
            if (U32AT(self, 0x158) == 0) {
                hdl = (u8*)fn_801E2EA8();
                ((void (*)(void*, u32))*(void**)(hdl + 0x2C))(*(void**)(hdl + 0x30), slot);
            }
            S32AT(self, 0x168) = S32AT(self, 0x168) - 1;
            U32AT(self, off) = 0;
        }
    }
    return 0;
}

}
