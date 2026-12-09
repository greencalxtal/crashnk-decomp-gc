// Engine unit .text 0x8001ED28..0x8001ED34: accessor of a 32-bit field read as
// 16 bits (1 function). Flags: cflags_engine in configure.py (GC/2.7).

struct Holder {
    char _00[0x34];
    unsigned int value;
};

extern "C" unsigned short fn_8001ED28(Holder* self) {
    return (unsigned short)self->value;
}
