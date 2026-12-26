// REL unit .text 0xD5C0C..0xD5C44: calls fn_1_13AEC4 on the pointer at +0x10,
// then fn_1_13A6D8 on the second argument.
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
    char pad[0x10];         // 0x00
    void* p;                // 0x10
};

extern "C" void fn_1_13AEC4(void* p, unsigned int key);
extern "C" void fn_1_13A6D8(void* p);

extern "C" void fn_1_D5C0C(TwinObj10* s, void* q) {
    fn_1_13AEC4(s->p, (unsigned int)q);
    fn_1_13A6D8(q);
}
