// REL unit .text 0x8605C..0x86088: calls fn_1_8407C with the pointer at
// +0x10 and the second and third arguments.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinObj10 {
    char pad[0x10];     // 0x00
    void* p;            // 0x10
};

extern "C" void fn_1_8407C(void* p, void* a, void* b);

extern "C" void fn_1_8605C(TwinObj10* s, void* a, void* b, void* c) {
    fn_1_8407C(s->p, b, c);
}
