// REL unit .text 0x208DC..0x208F0 (carved from auto/tu_020610).
//
// Returns the address of element `index` of an array of 0x170-byte blocks,
// field 0x168 of the block (the base already points at the array).
//
// Flags (cflags_rel, GC/2.7).

typedef unsigned char u8;

extern "C" u8* fn_1_208DC(u8* self, int index) {
    return self + index * 0x170 + 0x168;
}
