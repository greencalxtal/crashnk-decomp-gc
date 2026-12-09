// REL unit .text 0x6C8AC..0x6C90C (from tu_06c80c).
//
// Destructor helper: when the object is non-null, sets its vtable word at +0,
// runs the base destructor (fn_1_6C674, flags 0), then frees the object
// through fn_80006E00 when the count (a short) is positive. Returns the
// object.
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
extern char lbl_1_data_DE64;
void fn_1_6C674(void* object, s32 flags);
void fn_80006E00(void* object);

void* fn_1_6C8AC(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &lbl_1_data_DE64;
        fn_1_6C674(arg0, 0);
        if ((s16)arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
}
