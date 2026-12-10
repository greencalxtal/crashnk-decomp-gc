// REL unit .text 0x138CE8..0x138CF0 (carved from auto/tu_138bfc).
//
// Reads the byte at self+8.
//
// Flags (cflags_rel, GC/2.7).

typedef unsigned char u8;

extern "C" u8 fn_1_138CE8(u8* self) {
    return self[8];
}
