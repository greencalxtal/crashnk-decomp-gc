// REL unit .text 0x1D36D8..0x1D3FEC (from tu_1d36d8).
//
// fn_1_1D36D8(arg0, arg1): r31 = &lbl_1_data_27830, r30 =
//   &lbl_1_bss_519F0 kept. var27 = (FFB5==0 && FFB4==0 &&
//   fn_1_48B78()!=0 && FFB8==0) (byte globals, short-circuit order
//   FFB5, FFB4, 48B78, FFB8; fn_1_48B78 takes no arguments -- r3 at
//   the call is the leftover FFB4@ha lis). If !var27: f3 =
//   *(27830+0xC0); if (!(f3 >= *17260=0.0) via fcmpo+cror): return 1;
//   *(27830+0xC0) = *17278 (0.001f) * (f32)(u32)(*(*84C0+8)+8) +
//   f3 (retail via the 2^52 double magic against *17280); return 1.
//   Else: if *(27830+0xC0) == *17274 (-1.0f, fcmpu): return 1. If
//   == *17288 (-2.0f): goto tail. var = *1728C (2.3f) *
//   (*17278 * (f32)(u32)(*(*84C0+8)+0xC) - *(27830+0xC0)) (double
//   magic for the u32 load). If !(var >= *17290=1.0f) (fcmpo+cror):
//   goto block22. If *(s32*)(*lbl_1_bss_4FD8C+4) != 0: if (u8)arg1:
//   fn_1_1CA9EC(*4FD8C) (r3 pass-through); return 1; else return 0.
//   Else: var = 1.0f; if fn_1_1A2EDC(1,1,0)==0: return 1;
//   *(27830+0xC0) = *17288; if (*(u8*)(519F0+0x5E0)==0 &&
//   *(27830+0xC4)==-1): *(27830+0xC4) = fn_1_1031B8(*43CDC,
//   &27830+0xD0, 0,0,0, *17260, *17290). block22: if
//   *(u8*)(519F0+0x5E0): var = 1.0f - var; vec lerp from
//   &519F0+0x5E4 (3 floats) to &519F0+0x5F0 (3 floats) by var
//   (sp8/spC/sp10 = (1-var) scaled source, sp14/sp18/sp1C =
//   lerped, in retail store order); angle = *17294*(1-var) +
//   *17298*var; fn_800A72A0(&sp20mat, *17260, angle, *17260)
//   (four arguments: out + 3 floats; r4/r5/r6 at retail are the
//   *519F0+0x5DC chain loads for r27, not arguments);
//   fn_800A70F4(&sp20mat, &sp14vec); fn_800A67F4(r27, &sp20mat,
//   &519F0+0x600) where r27 = *(*(*(519F0+0x5DC)+0x1C)+0x10) + 0x20
//   (addi chain at 39A4-39B8: r4 = *(obj5DC+0x1C); r4 = *(r4+0x10);
//   r4 = *r4; r27 = r4+0x20). Then the 5E0/5FC branches with
//   fn_1_103308(*43CDC) + store -1 to +0xC4 + fn_1_1031B8(..., &
//   27830+0xE0, ...) or fn_1_1031B8(..., &27830+0xF4, ...) and
//   *(u8*)(519F0+0x5FC) = 0. Tail: fn_80112E94(arg0,
//   *(519F0+0x5DC)); return 1.
// fn_1_1D3AB0(void): obj = &lbl_1_bss_519F0 (r31 kept); if
//   *(obj+0x5DC)==0: fn_1_1A2EDC(1,1,0); return 0. t =
//   fn_1_4B37C(&lbl_1_data_27938, 0); *(u8*)(obj+0x5E0) = (t==0)
//   (cntlzw/srwi bool); *(f32*)&lbl_1_data_278F0 =
//   *17278 * ((double)(u32)(*(*(*84C0+8))+0xC) - *17280) via the
//   magic double (stores to &278F0); fn_1_E477C(*lbl_1_bss_3AEC0,
//   (u8)(t==0) via extrwi, &278F0, &17280, vC, &17278,
//   *17280-as-double in f1) -- seven arguments (r3..r8 + f1; r9 at
//   retail holds the leftover cntlzw(t) and is not an argument);
//   *(u8*)(obj+0x5FC) = (*(u8*)(obj+0x5E0) == 0); return 0.
// fn_1_1D3B90(void): base27830 (r30), g = *lbl_1_bss_1ED2C, list =
//   *(g+0x18); t = fn_1_1A2B38(&27830+0x124) (one argument);
//   eq = (fn_1_4B4AC(&27830+0x118,0) == t) as u8 (subf/cntlzw/srwi);
//   loop i < *(list+8) (reloaded): if fn_1_860D8(list,i):
//   sel = &27830+0x134 (or +0x130 if eq); fn_1_13A2DC(&sp8, 0x14,
//   &27830+0x138, sel, fn_1_85D04(list,i)) (variadic; fn_1_85D04
//   is two-argument -- r5 at retail calls is a leftover);
//   tmp = fn_1_9FF4(&27830+0x144, &sp8); if tmp: fn_1_13A2DC(
//   &sp1C, 0x14, &27830+0x150, count) with count pre-incremented
//   after copying to r6; fn_1_4B730(&sp1C, tmp). After loop:
//   fn_1_1A4574(&27830+0x158, 0); fn_1_1C30BC(
//   *(fn_1_1B9CA8(<1A4574 result>, &27830+0x174)+0x10), count)
//   (fn_1_1B9CA8 declared two-argument here; the decompiled
//   definition reads only r3); return 1.
// fn_1_1D3CBC(void): as 3B90 but with count29 =
//   fn_1_4B37C(&27830+0x180,0) gating the second format block
//   (cmpwi/subi/bne: only when old count29==0, decrementing it
//   regardless when tmp != 0); then token processing:
//   var27 = fn_1_9F9C(&27830+0x144, &sp18); src =
//   fn_1_F765C(&27830+0x1A0); f30 = *17260 (0.0);
//   *(u8*)&lbl_1_bss_52030 = 0; fn_1_1E5148(src, &27830+0x1A8,
//   &sp10, &sp14) (src in r3 pass-through); f29 = sp10;
//   buf52030 = &52030; f31 = *1729C (370.0); do { skip spaces
//   (byte==0x20 && (s8)byte!=0) counting in r5; copy token to
//   sp2C until space/NUL; *dst=0; var27 += consumed;
//   fn_1_1E5148(src, &sp2C, &sp8, &spC); f28 = sp8; if (f30+f28 >
//   370.0f) { if (f30 != 0.0f) fn_1_13A40C(&52030, &27830+0x1AC,
//   0x200); f30 = 0.0f; } fn_1_13A40C(&52030, &sp2C, 0x200);
//   f30 += f28; fn_1_1C730(&52030, &27830+0x1A8, 0x200) is
//   fn_1_13A40C; f30 += f29; } while ((s8)*var27 != 0);
//   fn_1_4B730(&27830+0x1B0, &52030); tail: mode = fn_1_59B60(
//   *fn_1_392DC(*lbl_1_bss_B834, 0)) ? 0x1B : 0x1A;
//   fn_1_103380(*lbl_1_bss_43CDC, mode, fn_1_85D04(list, i31) +
//   0x25); return 1.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
typedef double f64;

extern "C" {
extern char lbl_1_data_27830[];
extern char lbl_1_data_27938[];
extern char lbl_1_bss_519F0[];
extern char lbl_1_bss_52030[];
extern u8 lbl_1_bss_FFB4;
extern u8 lbl_1_bss_FFB5;
extern u8 lbl_1_bss_FFB8;
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_1ED2C;
extern void* lbl_1_bss_4FD8C;
extern void* lbl_1_bss_43CDC;
extern s32 lbl_1_bss_3AEC0;
extern void* lbl_1_bss_B834;
extern f32 lbl_1_data_278F0;
extern f32 lbl_1_rodata_17260;
extern f32 lbl_1_rodata_17274;
extern f32 lbl_1_rodata_17278;
extern f64 lbl_1_rodata_17280;
extern f32 lbl_1_rodata_17288;
extern f32 lbl_1_rodata_1728C;
extern f32 lbl_1_rodata_17290;
extern f32 lbl_1_rodata_17294;
extern f32 lbl_1_rodata_17298;
extern f32 lbl_1_rodata_1729C;
u8 fn_1_48B78(void);
void fn_1_1CA9EC(void* a);
s32 fn_1_1A2EDC(s32 a, s32 b, s32 c);
s32 fn_1_1031B8(void* mgr, void* name, s32 a, s32 b, s32 c, f32 f1, f32 f2);
void fn_1_103308(void* a, s32 arg);
void fn_800A72A0(void* out, f32 x, f32 y, f32 z);
void fn_800A70F4(void* a, void* b);
void fn_800A67F4(void* a, void* b, void* c);
void fn_80112E94(void* a, void* b);
s32 fn_1_4B37C(void* a, s32 b);
s32 fn_1_4B4AC(void* a, s32 b);
void fn_1_E477C(void* a, u8 b, f32* c, void* d, u32 e, void* f, f64 g);
void* fn_1_1A2B38(char* name);
u8 fn_1_860D8(void* a, s32 b);
s32 fn_1_85D04(void* a, s32 b);
void fn_1_13A2DC(void* a, s32 b, void* c, ...);
s8* fn_1_9FF4(void* a, void* b);
u8* fn_1_9F9C(void* a, void* b);
void fn_1_4B730(void* a, void* b);
void* fn_1_1A4574(char* name, s32* outIdx);
void* fn_1_1B9CA8(void* a, void* b);
void fn_1_1C30BC(void* a, s32 b);
void* fn_1_F765C(void* a);
void fn_1_1E5148(void* a, void* b, void* c, void* d);
void fn_1_13A40C(void* a, void* b, s32 c);
void* fn_1_392DC(void* base, u32 index);
u8 fn_1_59B60(void* a);
void fn_1_103380(void* a, s32 b, s32 c);
}

#define G27830(off) (*(s32*)(lbl_1_data_27830 + (off)))
#define GF27830(off) (*(f32*)(lbl_1_data_27830 + (off)))
#define G519(off) ((char*)lbl_1_bss_519F0 + (off))

extern "C" s32 fn_1_1D36D8(s32 arg0, u8 arg1) {
    char* g271 = lbl_1_data_27830;
    char* g519 = lbl_1_bss_519F0;
    u8 var27 = 0;
    f32 var_f31;

    if (lbl_1_bss_FFB5 == 0 && lbl_1_bss_FFB4 == 0 &&
        fn_1_48B78() != 0 && lbl_1_bss_FFB8 == 0) {
        var27 = 1;
    }
    if (var27 == 0) {
        f32 cur = GF27830(0xC0);

        if (cur >= lbl_1_rodata_17260) {
            f32 dt = lbl_1_rodata_17278 *
                     (f32)(u32)(*(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 8) + 8));

            GF27830(0xC0) = dt + cur;
        }
        return 1;
    }
    if (GF27830(0xC0) == lbl_1_rodata_17274) {
        return 1;
    }
    if (GF27830(0xC0) != lbl_1_rodata_17288) {
        u32 vC = *(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 8) + 0xC);

        var_f31 = lbl_1_rodata_1728C *
                  (lbl_1_rodata_17278 * (f32)vC - GF27830(0xC0));
        if (var_f31 >= lbl_1_rodata_17290) {
            if (*(s32*)((char*)lbl_1_bss_4FD8C + 4) != 0) {
                if (arg1 != 0) {
                    fn_1_1CA9EC(lbl_1_bss_4FD8C);
                    return 1;
                }
                return 0;
            }
            var_f31 = lbl_1_rodata_17290;
            if (fn_1_1A2EDC(1, 1, 0) == 0) {
                return 1;
            }
            GF27830(0xC0) = lbl_1_rodata_17288;
            if (*(u8*)(g519 + 0x5E0) == 0 && G27830(0xC4) == -1) {
                G27830(0xC4) = fn_1_1031B8(
                    lbl_1_bss_43CDC, g271 + 0xD0, 0, 0, 0,
                    lbl_1_rodata_17260, lbl_1_rodata_17290);
            }
        }
        if (*(u8*)(g519 + 0x5E0) != 0) {
            var_f31 = lbl_1_rodata_17290 - var_f31;
        }
        {
            f32 sp8v;
            f32 spCv;
            f32 sp10v;
            f32 sp14v;
            f32 sp18v;
            f32 sp1Cv;
            f32 mat[16];
            f32 inv = lbl_1_rodata_17290 - var_f31;
            f32 s0 = *(f32*)(g519 + 0x5E4) * inv;
            f32 s1 = *(f32*)(g519 + 0x5E8) * inv;
            f32 s2 = *(f32*)(g519 + 0x5EC) * inv;
            void* obj5DC = *(void**)(g519 + 0x5DC);
            void* itemPtr = *(void**)((char*)*(void**)((char*)obj5DC + 0x1C) + 0x10);
            char* r27 = (char*)*(void**)itemPtr + 0x20;
            f32 angle = lbl_1_rodata_17294 * inv + lbl_1_rodata_17298 * var_f31;

            sp8v = s0;
            spCv = s1;
            sp10v = s2;
            sp14v = s0 + *(f32*)(g519 + 0x5F0) * var_f31;
            sp18v = s1 + *(f32*)(g519 + 0x5F4) * var_f31;
            sp1Cv = s2 + *(f32*)(g519 + 0x5F8) * var_f31;
            fn_800A72A0(mat, lbl_1_rodata_17260, angle, lbl_1_rodata_17260);
            fn_800A70F4(mat, &sp14v);
            fn_800A67F4(r27, mat, g519 + 0x600);
            if (*(u8*)(g519 + 0x5E0) != 0) {
                if (G27830(0xC4) != -1) {
                    fn_1_103308(lbl_1_bss_43CDC, G27830(0xC4));
                    G27830(0xC4) = -1;
                    fn_1_1031B8(lbl_1_bss_43CDC, g271 + 0xE0, 0, 0, 0,
                                lbl_1_rodata_17260, lbl_1_rodata_17290);
                }
            } else if (*(u8*)(g519 + 0x5FC) != 0) {
                fn_1_1031B8(lbl_1_bss_43CDC, g271 + 0xF4, 0, 0, 0,
                            lbl_1_rodata_17260, lbl_1_rodata_17290);
                *(u8*)(g519 + 0x5FC) = 0;
            }
        }
    }
    fn_80112E94((void*)arg0, *(void**)(g519 + 0x5DC));
    return 1;
}

extern "C" s32 fn_1_1D3AB0(void) {
    char* obj = lbl_1_bss_519F0;
    s32 t;
    u32 vC;

    if (*(u32*)(obj + 0x5DC) == 0) {
        fn_1_1A2EDC(1, 1, 0);
        return 0;
    }
    t = fn_1_4B37C(lbl_1_data_27938, 0);
    *(u8*)(obj + 0x5E0) = (t == 0);
    vC = *(u32*)((char*)*(void**)((char*)lbl_1_bss_84C0 + 8) + 0xC);
    lbl_1_data_278F0 = lbl_1_rodata_17278 * (f32)vC;
    fn_1_E477C((void*)lbl_1_bss_3AEC0, (u8)(t == 0), &lbl_1_data_278F0,
               &lbl_1_rodata_17280, vC, &lbl_1_rodata_17278,
               lbl_1_rodata_17280);
    *(u8*)(obj + 0x5FC) = (*(u8*)(obj + 0x5E0) == 0);
    return 0;
}

extern "C" s32 fn_1_1D3B90(void) {
    char* base = lbl_1_data_27830;
    void* g = lbl_1_bss_1ED2C;
    void* list = *(void**)((char*)g + 0x18);
    s32 t31 = (s32)fn_1_1A2B38(base + 0x124);
    u8 eq = (fn_1_4B4AC(base + 0x118, 0) == t31);
    s32 count = 0;
    s32 i;

    for (i = 0; i < *(s32*)((char*)list + 8); i++) {
        if (fn_1_860D8(list, i) != 0) {
            char* sel = base + 0x134;
            char sp8buf[0x14];
            char sp1Cbuf[0x14];
            s8* tmp;

            if (eq != 0) {
                sel = base + 0x130;
            }
            fn_1_13A2DC(sp8buf, 0x14, base + 0x138, sel,
                        fn_1_85D04(list, i));
            tmp = fn_1_9FF4(base + 0x144, sp8buf);
            if (tmp != 0) {
                s32 idx = count;

                count++;
                fn_1_13A2DC(sp1Cbuf, 0x14, base + 0x150, idx);
                fn_1_4B730(sp1Cbuf, tmp);
            }
        }
    }
    fn_1_1C30BC(*(void**)((char*)fn_1_1B9CA8(
                             (void*)fn_1_1A4574(base + 0x158, 0),
                             base + 0x174) +
                         0x10),
                count);
    return 1;
}

extern "C" s32 fn_1_1D3CBC(void) {
    char* base = lbl_1_data_27830;
    void* g = lbl_1_bss_1ED2C;
    void* list = *(void**)((char*)g + 0x18);
    s32 t26 = (s32)fn_1_1A2B38(base + 0x124);
    u8 eq = (fn_1_4B4AC(base + 0x118, 0) == t26);
    s32 cnt29 = fn_1_4B37C(base + 0x180, 0);
    s32 i;

    for (i = 0; i < *(s32*)((char*)list + 8); i++) {
        s8* tmp;
        s8* str;
        char token0[128];
        void* src;
        f32 f30v = lbl_1_rodata_17260;
        f32 f29v;
        char* buf = lbl_1_bss_52030;

        if (fn_1_860D8(list, i) == 0) {
            continue;
        }
        {
            char* sel = base + 0x134;
            char sp18buf[0x14];

            if (eq != 0) {
                sel = base + 0x130;
            }
            fn_1_13A2DC(sp18buf, 0x14, base + 0x138, sel,
                        fn_1_85D04(list, i));
            tmp = fn_1_9FF4(base + 0x144, sp18buf);
        }
        if (tmp == 0) {
            continue;
        }
        {
            s32 wasZero = (cnt29 == 0);

            cnt29--;
            if (!wasZero) {
                continue;
            }
        }
        fn_1_4B730(base + 0x188, tmp);
        {
            char* sel = base + 0x134;
            char sp18buf[0x14];
            s32 i2;

            if (eq != 0) {
                sel = base + 0x130;
            }
            fn_1_13A2DC(sp18buf, 0x14, base + 0x194, sel,
                        fn_1_85D04(list, i));
            str = (s8*)fn_1_9F9C(base + 0x144, sp18buf);
        }
        src = fn_1_F765C(base + 0x1A0);
        *(u8*)lbl_1_bss_52030 = 0;
        {
            f32 out10;
            f32 out14;

            fn_1_1E5148(src, base + 0x1A8, &out10, &out14);
            f29v = out10;
        }
        for (;;) {
            s8* p;
            s8* dst;
            s32 skipped = 0;
            f32 out8;
            f32 outC;

            if (*(s8*)str == 0) {
                break;
            }
            p = str;
            while (*p == 0x20) {
                p++;
                skipped++;
            }
            dst = (s8*)token0;
            {
                s8* q = p;
                while (*q != 0x20 && *q != 0) {
                    skipped++;
                    *dst++ = *q++;
                }
            }
            *dst = 0;
            str = str + skipped;
            fn_1_1E5148(src, token0, &out8, &outC);
            if (f30v + out8 > lbl_1_rodata_1729C) {
                if (f30v != lbl_1_rodata_17260) {
                    fn_1_13A40C(buf, base + 0x1AC, 0x200);
                }
                f30v = lbl_1_rodata_17260;
            }
            fn_1_13A40C(buf, token0, 0x200);
            f30v = f30v + out8;
            fn_1_13A40C(buf, base + 0x1A8, 0x200);
            f30v = f30v + f29v;
        }
        fn_1_4B730(base + 0x1B0, buf);
        break;
    }
    {
        s32 mode = 0x1A;
        void* q = fn_1_392DC(lbl_1_bss_B834, 0);

        if (fn_1_59B60(*(void**)q) != 0) {
            mode = 0x1B;
        }
        fn_1_103380(lbl_1_bss_43CDC, mode,
                    fn_1_85D04(list, i) + 0x25);
    }
    return 1;
}
