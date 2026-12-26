// REL unit .text 0x144C74..0x144C9C: calls fn_1_13A368 with the second and
// fourth arguments. Near variant of fn_1_1448E8 (leaf_8006ea40), which
// forwards the second and third. 1 identical copy follows at 0x144C9C.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_13A368(void*, void*, void*);

extern "C" void fn_1_144C74(void* a, void* b, void* c, void* d) {
    fn_1_13A368(b, d, c);
}
