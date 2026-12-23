// REL unit .text 0x6C664..0x6C674 (from tu_06c664).
//
// A constructor that only installs its vtable (the class table at
// lbl_1_data_DD20) into +0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char lbl_1_data_DD20[]; // the vtable

void fn_1_6C664(void* self) {
    *(void**)self = lbl_1_data_DD20;
}
} // extern "C"
