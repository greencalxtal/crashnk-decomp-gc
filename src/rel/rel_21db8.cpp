// REL unit .text 0x21DB8..0x21DD8: appends a word to the array at +0x8 of the
// object in r3 and bumps the count at +0x28. The slot is 8 + 4 * count, with
// no bound check; the count is re-read after the store because a slot at
// +0x28 (count 8) aliases it.
//
// Names are local placeholders: only offsets and the access widths are
// verified from retail. r3 = object, r4 = value stored (a word).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

extern "C" void fn_1_21DB8(char* self, u32 value) {
    u32 count = *(u32*)(self + 0x28);
    u32* slots = (u32*)(self + 0x8);
    slots[count] = value;
    *(u32*)(self + 0x28) = *(u32*)(self + 0x28) + 1;
}
