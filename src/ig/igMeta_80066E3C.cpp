// Engine unit .text 0x80066E3C..0x80066E44: byte field accessor (fn_80066E3C).
// Flags: cflags_engine in configure.py (GC/2.7).

struct ByteField {
    char _00[0x24];
    unsigned char value;
};

extern "C" unsigned char fn_80066E3C(ByteField* self) {
    return self->value;
}
