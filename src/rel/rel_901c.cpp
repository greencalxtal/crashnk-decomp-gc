// REL unit .text 0x901C..0x9214 (from tu_00901c).
//
// fn_1_901C registers one entry in the 0x80-slot tables at lbl_1_bss_F18: it
// bails out when the current table (index lbl_1_data_1B38) is full, asks the
// allocator at lbl_1_bss_730+0x54 for a pool object (mode 0 for tables 1 and 2,
// 1 otherwise), runs fn_1_6DD8 on it, then stores the three arguments into the
// parallel arrays at +8/+0xC08/+0x1208 of the slot and advances the count.
// fn_1_9140 is a path test (two substrings), fn_1_91A8 the file-name part of a
// path (after the last backslash or slash, the whole string when there is
// none).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
extern int lbl_1_data_1B38;
extern int lbl_1_data_1B2C[];
extern char lbl_1_data_1B50[];
extern char lbl_1_data_1B54[];
extern u8 lbl_1_bss_F18[];
extern u32 lbl_1_bss_E78;
extern void* lbl_1_bss_730;

void* fn_1_136A10(void*, int);
void fn_1_6DD8(u32, u32, void*, u32, u32, int, int, int, int);
extern "C" char* strstr(const char*, const char*);
unsigned long strlen(const char*);

void fn_1_901C(u32 a, u32 b, u32 c, u32 d, u32 e) {
    int idx = lbl_1_data_1B38;
    if (lbl_1_data_1B2C[idx] >= 0x80)
        return;

    int mode = (idx >= 1 && idx < 3) ? 0 : 1;
    void* alloc = *(void**)((u8*)lbl_1_bss_730 + 0x54);
    void* pool = fn_1_136A10(alloc, mode);

    fn_1_6DD8(lbl_1_bss_E78, a, pool, d, e, 0, 0, 0, 0);

    int slot = lbl_1_data_1B2C[idx];
    int off = (idx << 9) + (slot << 2);
    lbl_1_data_1B2C[idx] = slot + 1;
    *(u32*)(lbl_1_bss_F18 + 8 + off) = a;
    *(u32*)(lbl_1_bss_F18 + 0xC08 + off) = b;
    *(u32*)(lbl_1_bss_F18 + 0x1208 + off) = c;
}

int fn_1_9140(char* path) {
    if (strstr(path, lbl_1_data_1B50) != 0)
        return 1;
    if (strstr(path, lbl_1_data_1B54) != 0)
        return 1;
    return 0;
}

char* fn_1_91A8(char* s) {
    int n = (int)strlen(s);
    for (int i = n - 2; i >= 0; i--) {
        char c = s[i];
        if (c == '\\' || c == '/')
            return s + i + 1;
    }
    return s;
}
} // extern "C"
