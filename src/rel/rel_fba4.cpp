// REL unit .text 0xFBA4..0xFC08 (from tu_00fba4): split a name at its second
// '_' and hand the rest to fn_1_22D004 with the table in lbl_1_bss_60990. When
// that returns -1, the byte at +0x1C of the table is set to 1.
//
// Names are local placeholders: only offsets, symbols and call targets are
// verified from retail. The first strchr result is advanced by one before the
// second search, and a null result is not checked, as in retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#ifdef PORT
#include <string.h>
#else
extern "C" char* strchr(const char*, int);
#endif

extern "C" {
extern char* lbl_1_bss_60990;
int fn_1_22D004(char* table, char* key);
}

extern "C" {
int fn_1_FBA4(const char* name) {
    char* q = strchr(strchr(name, '_') + 1, '_');
    int r = fn_1_22D004(lbl_1_bss_60990, q + 1);
    if (r == -1) {
        lbl_1_bss_60990[0x1C] = 1;
    }
    return r;
}
}
