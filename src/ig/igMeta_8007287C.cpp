// Engine unit .text 0x8007287C..0x80072888: extracts a 15-bit field at bit 16
// and shifts it into place (fn_8007287C). Flags: cflags_engine (GC/2.7).

struct Holder {
    char _00[0x34];
    unsigned int value;
};

extern "C" unsigned int fn_8007287C(Holder* self) {
    return (self->value & 0x7FFF) << 1;
}
