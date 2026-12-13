// REL unit .text 0x239468..0x23958C: case-insensitive compare
// of arg0 against arg1 over strlen(arg0) characters (ASCII
// A-Z folded by +0x20): -1/0/1 as arg0's folded char is
// below/equal/above arg1's folded char.

typedef unsigned char u8;
typedef signed char s8;
typedef signed long s32;

extern "C" {
s32 fn_1_239468(u8* arg0, u8* arg1);
s32 fn_1_2395CC(u8* s);
}

static inline s8 foldChar(u8 c) {
    s8 sc = (s8)c;
    if (sc >= 0x41 && sc <= 0x5A) {
        sc = (s8)(sc + 0x20);
    }
    return sc;
}

extern "C" s32 fn_1_239468(u8* arg0, u8* arg1) {
    s32 count = fn_1_2395CC(arg0);
    u8* p1 = arg1;
    u8* p0 = arg0;
    s32 ctr = count;
    if (count > 0) {
        for (;;) {
            s8 c1 = foldChar(*p1);
            s8 c0 = foldChar(*p0);
            if (c0 < c1) {
                return -1;
            }
            if (c0 > c1) {
                return 1;
            }
            p0++;
            p1++;
            ctr--;
            if (ctr == 0) {
                break;
            }
        }
    }
    return 0;
}
