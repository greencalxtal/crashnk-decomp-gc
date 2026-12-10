// Engine unit .text 0x80068EDC..0x80068EE8: extracts a 14-bit field at bit 16
// and shifts it into place (fn_80068EDC). Flags: cflags_engine (GC/2.7).

struct Holder {
    char _00[0x3c];
    unsigned int value;
};

extern "C" unsigned int fn_80068EDC(Holder* self) {
    return (self->value & 0x3FFF) << 2;
}
