// REL unit .text 0x4EDD8..0x4EDE8 (inside auto/tu_04e350): 0x14-byte array
// element accessor, field 0x2C.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;

extern "C" u32 fn_1_4EDD8(char* self, int index) {
    return *(u32*)(self + index * 0x14 + 0x2C);
}
