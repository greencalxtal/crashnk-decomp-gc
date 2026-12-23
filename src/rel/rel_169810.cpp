// REL unit .text 0x169810..0x16981C: sets the byte at +4 of the object at
// self+4.

extern "C" void fn_1_169810(char* self, unsigned char value) {
    *(unsigned char*)(*(char**)(self + 4) + 4) = value;
}
