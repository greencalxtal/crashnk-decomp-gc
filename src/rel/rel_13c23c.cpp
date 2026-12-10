// REL unit .text 0x13C23C..0x13C24C: stores 7 at +0x390 of the object and
// returns 0xD. Near variant of fn_1_13BC70, which returns 0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" int fn_1_13C23C(void* arg0) {
    *(int*)((char*)arg0 + 0x390) = 7;
    return 0xd;
}
