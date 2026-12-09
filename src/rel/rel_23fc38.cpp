// REL unit .text 0x23FC38..0x23FCA0 (from tu_23fc38).
//
// When the object is non-null, sets its word at +0 to a data label, runs
// fn_1_241A70 (flag 0), then, when the count (a short) is positive, calls
// fn_1_236F64 with the object, its word at +4 and flag 0x1A. Returns the object.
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
extern char lbl_1_data_348B8;
void fn_1_241A70(void* object, s32 flags);
void fn_1_236F64(void* object, void* field, s32 flags);

void* fn_1_23FC38(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &lbl_1_data_348B8;
        fn_1_241A70(arg0, 0);
        if ((s16)arg1 > 0) {
            fn_1_236F64(arg0, *(void**)((char*)arg0 + 4), 0x1a);
        }
    }
    return arg0;
}
}
