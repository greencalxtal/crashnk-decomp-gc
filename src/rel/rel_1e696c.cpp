// REL unit .text 0x1E696C..0x1E69EC: instance creation of a class with a
// 3-deep vtable chain, instance size 0x20. Near variant of the create shapes,
// which allocate smaller instances.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_twins.h"
IG_CREATE3(fn_1_1E696C, 0x20, lbl_801FEB08, lbl_1_data_2A2D0, lbl_1_data_2A3BC)
