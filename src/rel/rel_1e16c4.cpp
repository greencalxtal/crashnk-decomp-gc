// REL unit .text 0x1E16C4..0x1E1714: instance check.
// Returns the object when it is non-null and fn_8005A5AC accepts it against
// the class descriptor in lbl_80239380, null otherwise. 4 more copies.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" void* lbl_80239380;
extern "C" u8 fn_8005A5AC(void* object, void* descriptor);

extern "C" void* fn_1_1E16C4(void* object) {
    if (object != 0 && fn_8005A5AC(object, lbl_80239380) != 0) {
        return object;
    }
    return 0;
}
