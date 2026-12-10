// REL unit .text 0x9DEF8..0x9DF38: calls fn_1_235838 with 0x12, stores a data
// label at +0 and returns the object.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_235838(void* self, int n);
extern char lbl_1_data_FFAC;

extern "C" void* fn_1_9DEF8(void* arg0) {
    fn_1_235838(arg0, 0x12);
    *(void**)arg0 = &lbl_1_data_FFAC;
    return arg0;
}
