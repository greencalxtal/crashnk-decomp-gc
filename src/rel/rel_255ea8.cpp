// REL unit .text 0x255EA8..0x255F44 (inside auto/tu_255d38): endian fix-up of
// a value according to the kind at +0xC: kind 0 runs a float reader, kind 1
// reads 4 bytes and byte-swaps them in place.

extern "C" {
void fn_1_237C94(void*, char*);
void fn_1_237DA8(void*, char*, int);

char* fn_1_255EA8(char* self, char* value) {
    int kind = *(int*)(self + 0xC);
    if (kind == 0) {
        fn_1_237C94(*(void**)(self + 0x78), value);
    } else if (kind == 1) {
        fn_1_237DA8(*(void**)(self + 0x78), value, 4);
#ifndef PORT  // the stream is already little-endian
        unsigned char* b = (unsigned char*)value;
        unsigned char b0 = b[0], b1 = b[1];
        b[0] = b[3];
        b[1] = b[2];
        b[2] = b1;
        b[3] = b0;
#endif
    }
    return self;
}
}
