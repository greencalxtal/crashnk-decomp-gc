// Engine unit .text 0x8003D81C..0x8003D9A4: case-insensitive string compares.
//
// fn_8003D81C compares two NUL-terminated strings case-insensitively through
// the MSL upper-case map (retail __upper_map at 0x801FE210, defined by the
// ctype unit): it returns 0 when both strings end together or their
// upper-cased characters all match, otherwise -1/+1 by the first differing
// upper-cased pair. Characters are read as signed char, so a 0xFF byte is
// the -1 sentinel the inline toupper keeps (see _toupper in
// include/sdk/msl/ctype.h); upper-cased values are compared as unsigned
// bytes (0..255, apart from that -1 sentinel).
//
// fn_8003D900 is the bounded form over at most n characters through the
// lower-case map (retail __lower_map at 0x801FE110): the lowered values are
// kept in signed char, so bytes >= 0x80 lower to negative values and order
// accordingly, and a 0xFF byte again lowers to the -1 sentinel rather than
// the map's 0xFF entry. It returns 0 when the count expires, when a lowered
// NUL pair is reached, or when n <= 0 unsigned (i.e. n == 0).
// Flags: cflags_engine in configure.py (GC/2.7).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;

extern "C" unsigned char __lower_map[256];
extern "C" unsigned char __upper_map[256];

static inline int ig_toupper(int c) {
    return (c == -1 ? -1 : (int)__upper_map[(u8)c]);
}

static inline int ig_tolower(int c) {
    return (c == -1 ? -1 : (int)__lower_map[(u8)c]);
}

extern "C" int fn_8003D81C(const char* s1, const char* s2) {
    int result = 0;
    for (;;) {
        s8 c1 = (s8)*s1;
        s8 c2 = (s8)*s2;
        if (c1 == 0 && c2 == 0) {
            break;
        }
        if (c1 == 0 || c2 == 0) {
            goto diff;
        }
        if (ig_toupper(c1) == ig_toupper(c2)) {
            goto inc;
        }
    diff:
        result = ig_toupper(c1) > ig_toupper(c2) ? 1 : -1;
        break;
    inc:
        s1++;
        s2++;
        continue;
    }
    return result;
}

extern "C" int fn_8003D900(const char* s1, const char* s2, u32 n) {
    for (u32 i = 0; i < n; i++) {
        s8 c1 = (s8)ig_tolower((s8)*s1++);
        s8 c2 = (s8)ig_tolower((s8)*s2++);
        if (c1 < c2) {
            return -1;
        }
        if (c1 > c2) {
            return 1;
        }
        if (c1 == 0) {
            return 0;
        }
    }
    return 0;
}
