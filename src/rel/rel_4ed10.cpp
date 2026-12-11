// REL unit .text 0x4ED10..0x4ED20 (inside auto/tu_04e350): 0x14-byte array
// element accessor, field 0x20.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md).

typedef unsigned int u32;

extern "C" u32 fn_1_4ED10(char* self, int index) {
    return *(u32*)(self + index * 0x14 + 0x20);
}
