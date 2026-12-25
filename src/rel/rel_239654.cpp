// REL unit .text 0x239654..0x2396A0: in-place ASCII
// lowercasing (A-Z folded by +0x20) until the NUL terminator.

typedef unsigned char u8;
typedef signed char s8;

extern "C" {
u8* fn_1_239654(u8* arg0);
}

extern "C" u8* fn_1_239654(u8* arg0) {
    u8* p = arg0;
    for (;;) {
        u8 c = *p;
        if ((s8)c == 0) {
            break;
        }
        s8 sc = (s8)c;
        if (sc >= 0x41 && sc <= 0x5A) {
            sc = (s8)(sc + 0x20);
        }
        *p = (u8)sc;
        p++;
    }
    return arg0;
}
