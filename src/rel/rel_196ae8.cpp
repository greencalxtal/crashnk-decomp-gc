// REL unit .text 0x196AE8..0x196B1C: container trim helper. Releases the
// elements beyond the used count, with 0x18-byte elements. Variant of fn_1_17B71C
// (4-byte elements).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef int s32;

extern "C" void fn_800281F0(void* self, s32 used, s32 size);

extern "C" void fn_1_196AE8(void* arg0) {
    if (*(s32*)((char*)arg0 + 0xc) > *(s32*)((char*)arg0 + 8))
        fn_800281F0(arg0, *(s32*)((char*)arg0 + 8), 0x18);
}
