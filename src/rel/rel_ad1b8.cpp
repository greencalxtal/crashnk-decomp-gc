// REL unit .text 0xAD1B8..0xAD22C (auto/tu_0ad1b8).
// Sets one of five 0x40-byte slots: copies src into self + index*0x40 + 0x21
// and marks the block at +0x20, or clears the slot's first byte when src is
// null. Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_0ad1b8.s.
extern "C" {
void fn_1_13A368(void* dst, void* src, int size);

void fn_1_AD1B8(void* self, int index, void* src) {
    if (index >= 0 && index < 5) {
        if (src != 0) {
            fn_1_13A368((char*)self + index * 0x40 + 0x21, src, 0x40);
            *(unsigned char*)((char*)self + 0x20) = 1;
        } else {
            *(unsigned char*)((char*)self + index * 0x40 + 0x21) = 0;
        }
    }
}
}
