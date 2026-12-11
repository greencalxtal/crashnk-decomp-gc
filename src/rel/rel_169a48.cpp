// REL unit .text 0x169A48..0x169A54 (whole auto/tu_169a48): sets the byte at
// +0x28 of the object held at self+0x08.

extern "C" void fn_1_169A48(char* self, unsigned char value) {
    *(unsigned char*)(*(char**)(self + 0x08) + 0x28) = value;
}
