// REL unit .text 0x2A4890..0x2A48F8: sets the object's word at +0 to a data
// label, runs fn_1_2A51FC (flag 0), then, when the count (a short) is
// positive, calls fn_1_236F64 with the object, its word at +4 and flag 0xD.
// Returns the object. Near variant of rel/rel_9a4e4.cpp (flag 0x11); the
// second identical copy is at 0x2A9DB8.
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
extern char lbl_1_data_37C24;
void fn_1_2A51FC(void* object, s32 flags);
void fn_1_236F64(void* object, void* field, s32 flags);

void* fn_1_2A4890(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &lbl_1_data_37C24;
        fn_1_2A51FC(arg0, 0);
        if ((s16)arg1 > 0) {
            fn_1_236F64(arg0, *(void**)((char*)arg0 + 4), 0xd);
        }
    }
    return arg0;
}
}
