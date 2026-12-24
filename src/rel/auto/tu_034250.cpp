// REL unit .text 0x34250..0x34F88 (fn_1_34250 comparator, fn_1_3427C decoder).
// fn_1_34250 orders two s32 values for fn_8007B464: 1 if a < b, 0 if equal,
// -1 if a > b (retail computes this with subfc/subfe on the sign bits).
//
// fn_1_3427C reads a block of records from the bit stream `s` and feeds the
// manager objects (lbl_1_bss_53058, lbl_1_bss_43CDC) through the fn_1_1D4xxx
// and fn_1_3E5xx/3E6xx helpers. Its 0x3F0-byte stack frame is kept as one byte
// array `fr` at the retail offsets (the record buffer at 0x120 overlaps the
// scalar slots at 0x384..0x39C exactly as in retail), so the sizes and the
// stores line up with the asm.
// shortcut: the retail save/restore and the stack-argument slots of the 10-arg
// call fn_1_1D489C are written out as plain C, not matched instruction for
// instruction.

typedef unsigned char u8;
typedef signed long s32;
typedef unsigned long u32;
typedef float f32;

struct BitStream {
    u8 pad0[4];
    u8* data;  // 0x04
    u8 pad8[4];
    u32 bit;   // 0x0C
    u32 cap;   // 0x10
};

extern "C" {
extern u8* lbl_1_bss_28B0;   // Game*
extern u8* lbl_1_bss_1ED2C;  // record with the stream parameters
extern u8* lbl_1_bss_84C0;   // pointer to a holder; holder+0x10 -> object
extern s32 lbl_1_bss_43CDC;
extern s32 lbl_1_bss_53058;
extern s32 lbl_1_bss_B834;
extern s32 lbl_1_bss_C50C;
extern u8 lbl_1_data_3860[];
extern const u32 lbl_1_rodata_141D0[8];
extern const u32 lbl_1_rodata_141F0[8];
extern const u32 lbl_1_rodata_14210[8];
extern const u32 lbl_1_rodata_14230[8];
extern f32 lbl_1_rodata_14250;
extern f32 lbl_1_rodata_14254;

s32 fn_1_35188(BitStream* s, u32 nbits);
s32 fn_1_34F94(BitStream* s, u32 nbits);
void fn_1_13A2DC(u8* buf, s32 n, const char* fmt, ...);
void fn_1_4B8D4(void* msg, s32 a);
void fn_1_4BA9C(void* obj, s32 flag);
void fn_1_1D49CC(s32 m, s32 n, void* a, void* b, void* c, void* d);
void fn_1_1D4918(s32 m, s32 a, s32 b, s32 c, s32 d);
void fn_1_1D493C(s32 m, s32 a, s32 b, s32 c, s32 d);
void fn_1_1D4878(s32 m, s32 a, s32 b, s32 c);
void fn_1_1D489C(s32 m, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i);
void fn_1_1D48D0(s32 m, s32 a, s32 b, s32 c, s32 d);
void fn_1_1D48F4(s32 m, s32 a, s32 b, void* c, void* d, s32 e, s32 f, s32 g);
void fn_1_1D4A60(s32 m, s32 a, s32 b);
void fn_1_34F88(s32 n);
void fn_1_3E870(s32 c, void* s);
void fn_1_3E500(s32 c, s32 a, s32 b, s32 d);
void fn_1_3E644(s32 c, s32 a, s32 b, s32 d);
void fn_1_40404(s32 a, u32 b, s32 c);
s32 fn_1_80028(void* w, s32 mode, s32 a, s32 b);
s32 fn_1_59A10(s32 id);
s32 fn_1_83694(void* w);
void fn_1_391D8(void* self, void* arg);
void fn_1_103064(s32 v, s32 flag);
s32 fn_1_1031B8(s32 mgr, char* name, void* pos, s32 a, s32 b, f32 f1, f32 f2);
void fn_8007B464(void* base, s32 count, s32 size, ...);
}

#define A_(T, p, o) (*(T*)((u8*)(p) + (o)))
#define FRW(o) (*(s32*)(fr + (o)))
#define FBY(o) (*(u8*)(fr + (o)))

static inline u32 readFlag(BitStream* s) {
    u32 p = s->bit;
    if (p + 1 > s->cap) {
        return 0;
    }
    s->bit = p + 1;
    return ((s->data[p >> 3] >> (p & 7)) & 1) != 0;
}

static void copy8(u8* dst, const u32* src) {
    u32* d = (u32*)dst;
    for (s32 k = 0; k < 8; k++) {
        d[k] = src[k];
    }
}

extern "C" s32 fn_1_34250(void* pa, void* pb) {
    s32 a = *(s32*)pa;
    s32 b = *(s32*)pb;
    if (a < b) {
        return 1;
    }
    return a == b ? 0 : -1;
}

extern "C" void fn_1_3427C(void* ctx, BitStream* s) {
    u32 frame[0x400 / 4];
    u8* fr = (u8*)frame;
    u8* D = lbl_1_data_3860;
    s32 C = lbl_1_bss_C50C;
    s32 mode = A_(s32, lbl_1_bss_28B0, 0x180);
    s32 sub = A_(s32, lbl_1_bss_28B0, 0x184);
    s32 r27 = 0;
    s32 N = fn_1_35188(s, 4);
    s32 i;
    s32 k;

    (void)ctx;

    for (i = 0; i < N; i++) {
        FRW(0xE0 + 4 * i) = fn_1_35188(s, 4);
        FRW(0x100 + 4 * i) = fn_1_35188(s, 4);
        FRW(0xC0 + 4 * i) = fn_1_35188(s, 3);
        FRW(0xA0 + 4 * i) = fn_1_35188(s, 0x10);
        fn_1_13A2DC(fr + 0x10, 0x10, (char*)(D + 0xC0), i + 1);
        fn_1_4B8D4(fr + 0x10, FRW(0xC0 + 4 * i));
    }
    fn_1_4BA9C(D + 0xD0, A_(s32, lbl_1_bss_28B0, 0x18C) != 0);
    fn_1_1D49CC(lbl_1_bss_53058, N, fr + 0xE0, fr + 0x100, fr + 0xC0, fr + 0xA0);
    fn_1_4BA9C(D + 0xDC, readFlag(s));

    FBY(0x38C) = 0;
    s32 r17 = 0;
    if (mode == 1) {
        r17 = 1;
    } else if (mode == 0 && sub == 6) {
        r17 = 1;
        FBY(0x38C) = 1;
    }
    fn_1_4BA9C(D + 0xEC, 0);
    fn_1_1D4918(lbl_1_bss_53058, -1, -1, -1, -1);
    fn_1_1D493C(lbl_1_bss_53058, -1, -1, -1, -1);
    copy8(fr + 0x80, lbl_1_rodata_141D0);
    copy8(fr + 0x60, lbl_1_rodata_141F0);

    if (mode == 0) {
        if (sub == 2) {
            s32 a = readFlag(s);
            s32 b = readFlag(s);
            s32 c = readFlag(s);
            fn_1_1D4878(lbl_1_bss_53058, a, b, c);
            if (a && b && c) {
                r27 = 1;
            }
        } else if (sub == 3) {
            s32 r14 = fn_1_34F94(s, 3);
            copy8(fr + 0x20, lbl_1_rodata_14230);
            for (i = 0; i < N; i++) {
                FRW(0x60 + 4 * i) = fn_1_34F94(s, 6);
            }
            s32 r9 = fn_1_34F94(s, 3);
            fn_1_1D48F4(lbl_1_bss_53058, r14, 4, fr + 0x20, fr + 0x60, -1, r9, A_(s32, lbl_1_bss_28B0, 0x17C));
        } else if (sub == 6) {
            u8* W = lbl_1_bss_1ED2C;
            s32 r14 = A_(s32, W, 0x1A4);
            s32 r16 = A_(s32, W, 0x1A0);
            s32 r6 = fn_1_83694(W);
            fn_1_1D489C(lbl_1_bss_53058, r14, r16, r6, 0, A_(s32, W, 0x1AC), A_(s32, W, 0x1A8), 0, 0,
                        A_(s32, lbl_1_bss_28B0, 0x17C));
            r27 = 1;
            A_(s32, *(u8**)(lbl_1_bss_84C0 + 0x10), 0x40) = 0;
        } else if (sub == 5) {
            s32 r16 = fn_1_34F94(s, 8);
            s32 r18 = fn_1_34F94(s, 8);
            s32 r14 = A_(s32, lbl_1_bss_1ED2C, 0x188);
            s32 v = fn_1_35188(s, 0x18);
            fn_1_1D48D0(lbl_1_bss_53058, r16, r18, v, r14);
            if (r16 >= r18) {
                r27 = 1;
            }
        }
    } else if ((mode == 2 || mode == 3) && sub == 10) {
        s32 r14 = fn_1_34F94(s, 3);
        copy8(fr + 0x40, lbl_1_rodata_14210);
        for (i = 0; i < N; i++) {
            FRW(0x60 + 4 * i) = fn_1_34F94(s, 6);
        }
        s32 r8 = fn_1_34F94(s, 3);
        fn_1_1D48F4(lbl_1_bss_53058, r14, 4, fr + 0x40, fr + 0x60, r8, -1, A_(s32, lbl_1_bss_28B0, 0x17C));
    }

    // dispatch on the mode: 4 = record block B, 1 with sub 8 = block D,
    // everything else = block C (the per-record decoder).
    if (mode == 4) {
        FRW(0x120) = N;
        for (i = 0; i < N; i++) {
            s32 v;
            FRW(0x120 + 4 * i + 4) = fn_1_35188(s, 4);
            FRW(0x120 + 4 * i + 0x44) = fn_1_35188(s, 3);
            for (k = 0; k < N; k++) {
                FRW(0x120 + 0x20 * i + 4 * k + 0x64) = fn_1_35188(s, 0xA);
                FRW(0x120 + 0x20 * i + 4 * k + 0x164) = fn_1_35188(s, 0xA);
            }
            if (A_(s32, lbl_1_bss_28B0, 0x184) == 0x11) {
                s32 val = fn_1_35188(s, 0xA);
                fn_1_1D4A60(lbl_1_bss_53058, i, val);
            }
            v = fn_1_35188(s, 2);
            if (v == 0) {
                FRW(0x120 + 4 * i + 0x24) = 2;
            } else if (v == 1) {
                FRW(0x120 + 4 * i + 0x24) = 1;
            } else if (v == 2) {
                FRW(0x120 + 4 * i + 0x24) = 0;
            }
        }
        fn_1_3E870(C, fr + 0x120);
        fn_1_1031B8(lbl_1_bss_43CDC, (char*)(D + 0x100), 0, 0, 0, lbl_1_rodata_14250, lbl_1_rodata_14254);
        r27 = 1;
    } else if (mode == 1 && sub == 8) {
        s32 r14 = fn_1_35188(s, 5) + 1;
        s32 r15 = fn_1_35188(s, 0x14);
        if (r15 > 0 && fn_1_80028(lbl_1_bss_1ED2C, 2, A_(s32, lbl_1_bss_28B0, 0x17C), r15) != -1) {
            s32 p = fn_1_59A10(r14);
            fn_1_1D493C(lbl_1_bss_53058, 0, p, r15, 0);
            fn_1_4BA9C(D + 0xEC, 1);
        }
        r27 = 1;
    } else {
        // block C: per-record decoder
        FRW(0x394) = fn_1_35188(s, 4);
        FRW(0x388) = -1;
        FRW(0x384) = -1;
        fn_1_34F88(N);
        FRW(0x390) = mode - 2;
        FRW(0x39C) = r17 & 0xFF;
        s32 sortMode = ((mode == 2 || mode == 3) && sub == 10) || (mode == 0 && sub == 3);

        for (i = 0; i < N; i++) {
            s32 r22 = 0;
            s32 r21 = fn_1_35188(s, 5) + 1;
            s32 r20 = fn_1_35188(s, 4);
            u32 r29 = readFlag(s);
            s32 r19 = -1;
            u32 r18 = 0x927C0;
            s32 zero = 0;

            if (r29 && r20 > FRW(0x388)) {
                FRW(0x388) = r20;
                FRW(0x384) = i;
            }
            for (k = 0; k < FRW(0x394); k++) {
                s32 r16 = fn_1_35188(s, 0x14);
                fn_1_3E500(C, i, k, r16);
                if (r16 != 0 && (u32)r16 < r18) {
                    r18 = (u32)r16;
                    r19 = k;
                }
                if (r16 == 0) {
                    zero = 1;
                }
                r22 += r16;
            }
            if (zero) {
                r22 = 0;
            }
            if (A_(s32, lbl_1_bss_28B0, 0x180) == 0 && A_(s32, lbl_1_bss_28B0, 0x184) == 6 &&
                A_(s32, lbl_1_bss_1ED2C, 0x1A8) == A_(s32, lbl_1_bss_1ED2C, 0x1AC)) {
                r22 -= 0x2710;
            }
            if (FRW(0x39C) != 0 && r29 && r19 != -1) {
                if (fn_1_80028(lbl_1_bss_1ED2C, 2, A_(s32, lbl_1_bss_28B0, 0x17C), (s32)r18) == 0) {
                    s32 p = fn_1_59A10(r21);
                    fn_1_1D493C(lbl_1_bss_53058, i, p, (s32)r18, r19);
                    fn_1_4BA9C(D + 0xEC, 1);
                }
            }
            fn_1_3E500(C, i, -1, r22);
            if (FRW(0x39C) != 0 && r29 && !(mode == 1 && sub == 8)) {
                s32 r16;
                if (FBY(0x38C) != 0) {
                    r16 = fn_1_80028(lbl_1_bss_1ED2C, 0, A_(s32, lbl_1_bss_28B0, 0x17C), r22);
                } else {
                    r16 = fn_1_80028(lbl_1_bss_1ED2C, 1, A_(s32, lbl_1_bss_28B0, 0x17C), r22);
                }
                if (r16 != -1) {
                    s32 p = fn_1_59A10(r21);
                    fn_1_1D4918(lbl_1_bss_53058, i, p, r22, r16);
                    fn_1_4BA9C(D + 0xEC, 1);
                }
            }
            fn_1_3E644(C, i, r21, r20);
            if (sortMode) {
                u32 bit = (r29 == 1) ? 1 : 0;
                FRW(0x80 + 4 * i) = (s32)(bit | ((u32)r21 << 1) | ((u32)FRW(0x60 + 4 * i) << 21));
            } else {
                fn_1_40404(r21, r29, r20);
            }
            if (r29 && r20 == 0) {
                if ((u32)FRW(0x390) <= 1 ||
                    (mode == 0 && (sub == 1 || sub == 6 || sub == 4))) {
                    fn_1_391D8((void*)lbl_1_bss_B834, (void*)1);
                    r27 = 1;
                }
            }
        }
        fn_1_4B8D4(D + 0x114, FRW(0x384));
        for (s32 r14 = N; r14 < 8; r14++) {
            for (k = 0; k < FRW(0x394); k++) {
                fn_1_3E500(C, r14, k, 0);
            }
            fn_1_3E500(C, r14, -1, 0);
            fn_1_3E644(C, r14, -1, r14);
        }
        if (sortMode) {
            fn_8007B464(fr + 0x80, N, 4, fn_1_34250);
            for (i = 0; i < N; i++) {
                u32 x = (u32)FRW(0x80 + 4 * i);
                fn_1_40404((s32)((x >> 1) & 0x7FFF), x & 1, i);
            }
        }
    }

    fn_1_103064(lbl_1_bss_43CDC, r27 != 0 ? 0 : 1);
}
