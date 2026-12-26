// REL unit .text 0x80004..0x80028: forwards the pointer at +0x38 to fn_1_89108.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

extern "C" char* fn_1_89108(void*, int, int, int);

// const: the load is scheduled before the LR store, as in retail.
extern "C" char* fn_1_80004(const void* self, int kind, int sub, int idx) {
    return fn_1_89108(*(void**)((char*)self + 56), kind, sub, idx);
}
