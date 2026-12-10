// REL unit .text 0x138AA8..0x138AD4: reports the second argument through
// OSReport and returns 0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" void OSReport(const char* fmt, ...);

extern "C" int fn_1_138AA8(void* unused, const char* fmt) {
    OSReport(fmt);
    return 0;
}
