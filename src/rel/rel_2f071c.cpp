// REL unit .text 0x2F071C..0x2F0790: object setup. Stores the three data
// labels at +0 behind repeated null tests, then, when the short count is
// positive, calls fn_1_236F64 with the word at +4 and flag 0xF. Returns the
// object. Variant of fn_1_37F70 (flag 0x10).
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
extern char lbl_1_data_39288;
extern char lbl_1_data_369F8;
extern char lbl_1_data_3CF0;
void fn_1_236F64(void* object, void* field, s32 flags);

void* fn_1_2F071C(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        *(void**)arg0 = &lbl_1_data_39288;
        if (arg0 != 0) {
            *(void**)arg0 = &lbl_1_data_369F8;
            if (arg0 != 0) {
                *(void**)arg0 = &lbl_1_data_3CF0;
            }
        }
        if ((short)arg1 > 0) {
            fn_1_236F64(arg0, *(void**)((char*)arg0 + 4), 0xf);
        }
    }
    return arg0;
}
}
