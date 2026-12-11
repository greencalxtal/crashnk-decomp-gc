// REL unit .text 0x2921D8..0x292208 (inside auto/tu_292080): stores the value
// at +0x54 of every element of the pointer array at +0x290 (count at +0x28C).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;

extern "C" void fn_1_2921D8(char* self, u32 value) {
    for (int i = 0; i < *(int*)(self + 0x28C); i++)
        *(u32*)(*(u32*)(*(u32*)(self + 0x290) + i * 4) + 0x54) = value;
}
