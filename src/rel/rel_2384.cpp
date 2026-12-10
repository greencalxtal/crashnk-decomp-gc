// REL unit .text 0x2384..0x2394: returns the byte at lbl_1_data_AB50.
// Near variant of fn_1_9E44, which loads a word from a bss label.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_AB50;

int fn_1_2384(void) {
    return *(unsigned char*)&lbl_1_data_AB50;
}
}
