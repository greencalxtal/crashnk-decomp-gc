// REL unit .text 0x1A6224..0x1A625C (GUI key compare, from tu_1a4574).
//
// Compares two 12-byte keys; returns true when they are equal.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" int memcmp(const void* a, const void* b, u32 n);

extern "C" bool fn_1_1A6224(void* self, void* a, void* b) {
    return memcmp(a, b, 12) == 0;
}
