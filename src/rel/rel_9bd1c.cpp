// REL unit .text 0x9BD1C..0x9BD94: writes two vtable words into the object,
// calls a base-setup helper between them, then forwards the field at +4 with
// flag 0x11 when the short argument is positive. 3 more copies, each with its
// own first vtable label.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" {
extern char lbl_1_data_FD20;
extern char lbl_1_data_FCD0;
void fn_1_235120(void* object, s32 arg);
void fn_1_236F64(void* object, void* field, s32 flags);

void* fn_1_9BD1C(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &lbl_1_data_FD20;
        if (arg0 != 0) {
            *(void**)arg0 = &lbl_1_data_FCD0;
            fn_1_235120(arg0, 0);
        }
        if ((short)arg1 > 0) {
            fn_1_236F64(arg0, *(void**)((char*)arg0 + 4), 0x11);
        }
    }
    return arg0;
}
}
