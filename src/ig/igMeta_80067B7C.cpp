// Engine unit .text 0x80067B7C..0x80067B84: byte field accessor (fn_80067B7C).
// Flags: cflags_engine in configure.py (GC/2.7).

struct ByteField {
    char _00[0x25];
    unsigned char value;
};

extern "C" unsigned char fn_80067B7C(ByteField* self) {
    return self->value;
}
