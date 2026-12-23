// REL unit .text 0xECEF8..0xECF04: flag bit 2 of a node flag word.
//
// Offsets and call targets are verified from the retail disassembly. Names
// are placeholders.

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" u8 fn_1_ECEF8(u32* flags) {
    return (*flags >> 2) & 1;
}
