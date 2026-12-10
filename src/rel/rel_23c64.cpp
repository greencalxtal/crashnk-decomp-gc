// REL unit .text 0x23C64..0x23C6C: word getter at +4.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void* fn_1_23C64(void* arg0) {
    return *(void**)((char*)arg0 + 4);
}
