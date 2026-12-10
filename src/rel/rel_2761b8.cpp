// REL unit .text 0x2761B8..0x276230: destructor helper with six null tests.
// When the object is non-null, loads its word at +8 and calls fn_1_236D24 on
// it when that word is non-null, then calls fn_1_236F64 with (object, 0x10,
// 0xe) when the count (a short) is positive. Returns the object. Variant of
// fn_1_25A380, which has three null tests and a member at +4.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" void fn_1_236D24(void*);
extern "C" void fn_1_236F64(void*, s32, s32);

#pragma force_active on

extern "C" void* fn_1_2761B8(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                if (arg0 != 0) {
                    if (arg0 != 0) {
                        if (arg0 != 0) {
                            void* member = *(void**)((char*)arg0 + 8);
                            if (member != 0) {
                                fn_1_236D24(member);
                            }
                        }
                    }
                }
            }
        }
        if ((short)arg1 > 0) {
            fn_1_236F64(arg0, 0x10, 0xe);
        }
    }
    return arg0;
}
