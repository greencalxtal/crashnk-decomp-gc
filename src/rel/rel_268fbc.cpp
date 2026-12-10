// REL unit .text 0x268FBC..0x269028: destructor helper. When the object is
// non-null, calls fn_1_275B84 on the object and its word at +4 when that word
// is non-null, then calls fn_1_236F64 with (object, 0xc, 0xe) when the count
// (a short) is positive. Returns the object. Variant of fn_1_25A380, which
// passes 0x10 and a different first callee. 1 identical copy elsewhere in the
// REL.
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

extern "C" void fn_1_275B84(void*, void*);
extern "C" void fn_1_236F64(void*, s32, s32);

#pragma force_active on

extern "C" void* fn_1_268FBC(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                void* member = *(void**)((char*)arg0 + 4);
                if (member != 0) {
                    fn_1_275B84(arg0, member);
                }
            }
        }
        if ((s16)arg1 > 0) {
            fn_1_236F64(arg0, 0xc, 0xe);
        }
    }
    return arg0;
}
