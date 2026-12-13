// REL unit .text 0x1E547C..0x1E5598 (fn_1_1E547C): replace every
// occurrence of a needle string in a pooled buffer, substituting a
// single character; the count of replacements goes through the out
// pointer. Returns the pooled buffer, or null when the needle is
// absent. Verified against the retail disassembly (the fifth register
// at call sites is a leftover, not an argument; the m2c draft's
// signature shows four real arguments).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;

struct Vt136 {
    u8 pad00[0x1C];
    char* (*slot1C)(void* self, s32 n);       // +0x1C
};

struct Glob730 {
    u8 pad000[0x54];
    void* f54;        // +0x54
};

extern "C" {
void* fn_1_136A10(void* a, s32 b);
char* strstr(const char* haystack, const char* needle);
unsigned long strlen(const char* s);
void* memcpy(void* dst, const void* src, unsigned long n);
extern Glob730* lbl_1_bss_730;
}

extern "C" char* fn_1_1E547C(char* arg0, const char* arg1, s8 arg2, s32* arg3) {
    *arg3 = 0;
    if (strstr(arg0, arg1) == 0)
        return 0;
    void* obj = fn_1_136A10(lbl_1_bss_730->f54, 2);
    char* buf = ((Vt136*)*(void***)obj)->slot1C(obj, (s32)strlen(arg0) + 1);
    char* src = arg0;
    char* dst = buf;
    for (;;) {
        char* p = strstr(src, arg1);
        if (p == 0)
            break;
        s32 n = (s32)(p - src);
        memcpy(dst, src, n);
        dst = dst + n;
        *dst = (char)arg2;
        dst = dst + 1;
        src = src + n + (s32)strlen(arg1);
        *arg3 = *arg3 + 1;
    }
    memcpy(dst, src, strlen(src) + 1);
    return buf;
}
