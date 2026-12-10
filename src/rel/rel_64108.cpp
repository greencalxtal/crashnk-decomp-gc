// REL unit .text 0x64108..0x64170 (from tu_063fac).
//
// Constructor-style helper: when the object is non-null, sets its word at +4
// to a data label, its word at +0x30 to that label plus 0x10, runs fn_1_53520
// (flags 0), then frees the object through fn_80006E00 when the count (a short)
// is positive. Returns the object.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;
typedef short s16;

extern "C" {
extern char lbl_1_data_CD88;
void fn_1_53520(void* object, s32 flags);
void fn_80006E00(void* object);

void* fn_1_64108(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)((char*)arg0 + 4) = &lbl_1_data_CD88;
        *(void**)((char*)arg0 + 0x30) = (char*)&lbl_1_data_CD88 + 0x10;
        fn_1_53520(arg0, 0);
        if ((s16)arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
}
