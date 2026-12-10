// REL unit .text 0x29710C..0x297174 (from tu_29710c).
//
// When the object is non-null, sets its word at +0 to a data label, runs
// fn_1_2A0EC4 (flag 0), then, when the count (a short) is positive, calls
// fn_1_236F64 with the object, its word at +4 and flag 0. Returns the object.
// The same shape as rel_9a4e4, which passes 0x11 as the last flag.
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
extern char lbl_1_data_36F04;
void fn_1_2A0EC4(void* object, s32 flags);
void fn_1_236F64(void* object, void* field, s32 flags);

void* fn_1_29710C(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &lbl_1_data_36F04;
        fn_1_2A0EC4(arg0, 0);
        if ((s16)arg1 > 0) {
            fn_1_236F64(arg0, *(void**)((char*)arg0 + 4), 0);
        }
    }
    return arg0;
}
}
