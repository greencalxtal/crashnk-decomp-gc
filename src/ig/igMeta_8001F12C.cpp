// Engine unit .text 0x8001F12C..0x8001F204: parse a flag value from a string
// (1 function). Retail name unknown; it keeps its fn_ symbol.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// sscanf reads two numbers first (the second is the count); on failure the
// text is compared against two literals at +8/+0x10 of lbl_801F0F38.
// EQUIVALENT: 88.9 % match, the only real differences are `addi r4,r31,0`
// versus `mr r4,r31` for the format argument and addic/subic for the boolean.

extern "C" int sscanf(const char* str, const char* fmt, ...);
extern "C" int fn_8003D900(const char* a, const char* b, int n);
extern "C" char lbl_801F0F38[];

extern "C" int fn_8001F12C(void* self, unsigned char* out, char* str) {
    char* base = lbl_801F0F38;
    int v1 = 0;
    int v0 = 0;
    sscanf(str, base, &v0, &v1);
    if (v1 > 0) {
        *out = v0 != 0;
        return v1;
    }
    if (fn_8003D900(base + 8, str, 4) == 0) {
        *out = 1;
        return 4;
    }
    if (fn_8003D900(base + 0x10, str, 5) == 0) {
        *out = 0;
        return 5;
    }
    return 0;
}
