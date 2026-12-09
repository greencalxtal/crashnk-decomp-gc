// REL unit .text 0x25924..0x25984 (from tu_0255cc).
//
// Destructor helper: when the object is non-null, sets its vtable word at +4,
// runs the base destructor (fn_1_168FC4, flags 0), then frees the object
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
extern char lbl_1_data_32D8;
void fn_1_168FC4(void* object, s32 flags);
void fn_80006E00(void* object);

void* fn_1_25924(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)((char*)arg0 + 4) = &lbl_1_data_32D8;
        fn_1_168FC4(arg0, 0);
        if ((s16)arg1 > 0) {
            fn_80006E00(arg0);
        }
    }
    return arg0;
}
}
