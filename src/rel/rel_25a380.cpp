// REL unit .text 0x25A380..0x25A3EC: destructor helper. When the object is
// non-null, calls fn_1_25AED4 on the object and its word at +4 when that word
// is non-null, then calls fn_1_236F64 with (object, 0x10, 0xe) when the count
// (a short) is positive. Returns the object. Near variant of fn_1_241C5C,
// which uses a different member offset and call arguments. 4 identical copies
// elsewhere in the REL.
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

extern "C" void fn_1_25AED4(void*, void*);
extern "C" void fn_1_236F64(void*, s32, s32);

#pragma force_active on

extern "C" void* fn_1_25A380(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                void* member = *(void**)((char*)arg0 + 4);
                if (member != 0) {
                    fn_1_25AED4(arg0, member);
                }
            }
        }
        if ((s16)arg1 > 0) {
            fn_1_236F64(arg0, 0x10, 0xe);
        }
    }
    return arg0;
}
