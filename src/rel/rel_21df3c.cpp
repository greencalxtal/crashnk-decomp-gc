// REL unit .text 0x21DF3C..0x21DFB0: instance creation of a class with a
// 2-deep vtable chain, instance size 0x2C. Near variant of fn_1_19EC04
// (create2_8), which allocates 0x8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_twins.h"
IG_CREATE2(fn_1_21DF3C, 0x2c, lbl_1_data_3183C, lbl_1_data_317EC)
