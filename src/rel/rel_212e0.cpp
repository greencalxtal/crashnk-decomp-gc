// REL unit .text 0x212E0..0x21334: destructor helper without the vtable
// store: calls fn_1_20F14 with flags 0, then frees the object through
// fn_80006E00 when the count (a short) is positive. Returns the object. Near
// variant of fn_1_25924, which also stores a vtable word at +4. 1 identical
// copy elsewhere in the REL.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" void fn_1_20F14(void*, s32);
extern "C" void fn_80006E00(void*);

extern "C" void* fn_1_212E0(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        fn_1_20F14(arg0, 0);
        if ((short)arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
