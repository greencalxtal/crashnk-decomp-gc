// REL unit .text 0x25AC18..0x25AC40: forwards the word at +4 of the object at
// +0x1c to fn_1_25B340. Near variant of fn_1_EF18 (forward_field4), which
// forwards the word at +4 of the object itself. 1 identical copy follows.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" void fn_1_25B340(void*, float);

extern "C" void fn_1_25AC18(void* arg0, float farg0) {
    void* p = *(void**)((char*)arg0 + 0x1c);
    fn_1_25B340(*(void**)((char*)p + 4), farg0);
}
