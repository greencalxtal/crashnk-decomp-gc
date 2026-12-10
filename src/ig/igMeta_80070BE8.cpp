// Engine unit .text 0x80070BE8..0x80070BF4: 16-bit field accessor reading a
// 32-bit slot (fn_80070BE8). Flags: cflags_engine in configure.py (GC/2.7).

struct Holder {
    char _00[0x34];
    unsigned int value;
};

extern "C" unsigned short fn_80070BE8(Holder* self) {
    return (unsigned short)self->value;
}
