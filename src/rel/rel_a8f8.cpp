// REL unit .text 0xA8F8..0xA954 (from tu_00a85c).
//
// When the object is non-null, sets its word at +4 to one of two data labels
// (the second store follows the same null test), then frees the object
// through fn_80006E00 when the count (a short) is positive. Returns the object.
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
extern char lbl_1_data_1D54;
extern char lbl_1_data_1D70;
void fn_80006E00(void* object);

void* fn_1_A8F8(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)((char*)arg0 + 4) = &lbl_1_data_1D54;
        if (arg0 != 0) {
            *(void**)((char*)arg0 + 4) = &lbl_1_data_1D70;
        }
        if ((s16)arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
}
