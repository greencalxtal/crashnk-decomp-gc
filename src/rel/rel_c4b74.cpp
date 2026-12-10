// REL unit .text 0xC4B74..0xC4BE4 (from tu_0c4b74).
//
// When the object is non-null: sets its word at +4 to a data label; then, under
// the same null test, sets it to a second label and calls fn_1_C2EE8 (flag 0).
// Frees the object through fn_80006E00 when the count (a short) is positive.
// Returns the object.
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
extern char lbl_1_data_116E4;
extern char lbl_1_data_116C8;
void fn_1_C2EE8(void* object, s32 flags);
void fn_80006E00(void* object);

void* fn_1_C4B74(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)((char*)arg0 + 4) = &lbl_1_data_116E4;
        if (arg0 != 0) {
            *(void**)((char*)arg0 + 4) = &lbl_1_data_116C8;
            fn_1_C2EE8(arg0, 0);
        }
        if ((s16)arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
}
