// REL unit .text 0x13BB04..0x13BB20 (carved from auto/tu_13b304).
//
// Stores a pair of words in entry `index` (8-byte entries, fields 0x54/0x58)
// when the index is below 3.
//
// Flags (cflags_rel, GC/2.7).

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" void fn_1_13BB04(u8* self, int index, u32 a, u32 b) {
    if (index < 3) {
        *(u32*)(self + index * 8 + 0x54) = a;
        *(u32*)(self + index * 8 + 0x58) = b;
    }
}
