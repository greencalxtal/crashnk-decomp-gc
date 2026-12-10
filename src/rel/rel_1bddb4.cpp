// REL unit .text 0x1BDDB4..0x1BDDE0: calls fn_1_1C35F4 with self, the address
// of fn_1_1BDAAC and 0.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" void fn_1_1C35F4(void* self, void* callback, int n);
extern "C" void fn_1_1BDAAC();

extern "C" void fn_1_1BDDB4(void* self) {
    fn_1_1C35F4(self, (void*)fn_1_1BDAAC, 0);
}
