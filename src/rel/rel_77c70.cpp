// REL unit .text 0x77C70..0x77C7C: copies the word at +0x18 to +0x14.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinMove {
    char pad[0x14];     // 0x00
    int f14;            // 0x14
    int f18;            // 0x18
};

extern "C" void fn_1_77C70(TwinMove* s) {
    s->f14 = s->f18;
}
