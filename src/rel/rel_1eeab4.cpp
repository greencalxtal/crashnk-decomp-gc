// REL unit .text 0x1EEAB4..0x1EEAE4 (fn_1_1EEAB4): append arg2 to the
// list loaded from arg0 + arg1*4 + 0x224 through fn_8005B9F8.
// Verified against the retail disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef signed long s32;

extern "C" void fn_8005B9F8(void* list, void* item);

extern "C" void fn_1_1EEAB4(void* arg0, s32 arg1, void* arg2) {
    void* list = *(void**)((char*)arg0 + arg1 * 4 + 0x224);
    fn_8005B9F8(list, arg2);
}
