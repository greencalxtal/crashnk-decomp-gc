// REL unit .text 0xCA924..0xCA96C: calls fn_1_C2D88 on the object, stores two
// data labels at +4 (the second wins) and returns the object. Near variant of
// fn_1_A0E40, which stores one label.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_C2D88(void*, void*, unsigned long);
extern char lbl_1_data_116C8;
extern char lbl_1_data_11B10;

extern "C" void* fn_1_CA924(void* arg0, void* object, unsigned long arg) {
    fn_1_C2D88(arg0, object, arg);
    *(void**)((char*)arg0 + 4) = &lbl_1_data_116C8;
    *(void**)((char*)arg0 + 4) = &lbl_1_data_11B10;
    return arg0;
}
