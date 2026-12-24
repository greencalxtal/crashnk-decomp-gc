// REL unit .text 0x2EA6EC..0x2EA998 (tu_2ea6ec).
//
// qhull statistics: clear the per-statistic flags and the stat table, the
// selection walk over the statistic order, and the qh_initstatistics-style
// init that checks qhstat.next and copies the stat values into the table.
// The global state lives in lbl_1_bss_67F78 (qhstat) and lbl_1_bss_67F10 (qhT).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef unsigned char u8;
typedef signed char s8;
typedef short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

extern char lbl_1_bss_67F10[];
extern char lbl_1_bss_67F78[];
extern char lbl_1_rodata_24A40[];
extern f32 lbl_1_rodata_24698;
extern f32 __float_max;

// qhstat at lbl_1_bss_67F78.
#define S_S32(o) (*(s32*)(lbl_1_bss_67F78 + (o)))
#define S_U32(o) (*(u32*)(lbl_1_bss_67F78 + (o)))
#define S_F32(o) (*(f32*)(lbl_1_bss_67F78 + (o)))
#define S_U8(o) (*(u8*)(lbl_1_bss_67F78 + (o)))

// qhT at lbl_1_bss_67F10: the error stream pointer is at +0x34.
#define Q_PTR(o) (*(void**)(lbl_1_bss_67F10 + (o)))

extern "C" {
void fn_1_2EA99C(void);
void fn_1_2EA0D0(void* fp, const char* string);
void fn_1_2D43FC(void* fp);
void fn_1_2BB1B4(void* ctx, const char* fmt, ...);
void fn_1_2ECFC0(void);
void fn_1_2ECB40(void);
void fn_1_2EC664(void);
void fn_1_2EC2BC(void);
void fn_1_2EC0B4(void);
void fn_1_2EBE08(void);
void fn_1_2EB994(void);
void fn_1_2EB680(void);
void fn_1_2EB26C(void);
void fn_1_2EAF1C(void);
void exit(int);

void fn_1_2EA6EC(void* fp, const char* string) {
    s32 n = 0xDB;
    char* p = lbl_1_bss_67F78 + 0xDB;

    do {
        p -= 1;
        *(u8*)(p + 0xA51) = 0;
        n -= 1;
    } while (n != 0);
    fn_1_2EA99C();
    fn_1_2EA0D0(fp, string);
    fn_1_2D43FC(fp);
}

s32 fn_1_2EA764(s32 arg0, s32* arg1) {
    s32 i = arg0;
    s32 result = 0;
    s32 next;

    if (S_U8(0x976 + S_U8(0x36C + i)) == 0) {
        i += 1;
    }
    next = S_S32(0xB50);
    while (i < next && S_U8(0x976 + S_U8(0x36C + i)) != 0) {
        u32 j = S_U8(0x36C + i);
        u32 t = S_U8(0x976 + j);
        s32 match;

        if ((s8)t > 5) {
            match = S_F32(4 * j) == S_F32(0xB2C + 4 * t);
        } else if ((s8)t == 5) {
            match = 0;
        } else {
            match = S_S32(4 * j) == S_S32(0xB2C + 4 * t);
        }
        if (!match && S_U8(0xA51 + j) == 0) {
            result = 1;
        }
        i += 1;
    }
    *arg1 = i;
    return result;
}

void fn_1_2EA86C(void) {
    s32 i;
    u32 next;

    S_S32(0xB50) = 0;
    fn_1_2ECFC0();
    fn_1_2ECB40();
    fn_1_2EC664();
    fn_1_2EC2BC();
    fn_1_2EC0B4();
    fn_1_2EBE08();
    fn_1_2EB994();
    fn_1_2EB680();
    fn_1_2EB26C();
    fn_1_2EAF1C();

    next = S_U32(0xB50);
    if (next > 0xE5) {
        fn_1_2BB1B4(Q_PTR(0x34), lbl_1_rodata_24A40, next, 0xE5);
        exit(1);
    }

    S_S32(0xB30) = 0;
    S_S32(0xB34) = 0;
    S_S32(0xB3C) = 0x7FFFFFFF;
    S_S32(0xB38) = 0x80000000;
    S_F32(0xB44) = lbl_1_rodata_24698;
    S_F32(0xB4C) = __float_max;
    S_F32(0xB48) = -__float_max;

    {
        u8* src = (u8*)(lbl_1_bss_67F78 + 0x976);
        s32* dst = (s32*)lbl_1_bss_67F78;

        i = 0xDB;
        do {
            u32 t = *src;

            if ((s8)t > 5) {
                *(f32*)dst = S_F32(0xB2C + 4 * t);
            } else if ((s8)t != 0) {
                *dst = S_S32(0xB2C + 4 * t);
            }
            src += 1;
            dst += 1;
            i -= 1;
        } while (i != 0);
    }
}
}
