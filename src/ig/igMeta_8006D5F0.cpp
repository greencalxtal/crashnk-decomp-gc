// Engine unit .text 0x8006D5F0..0x8006D5F8: halfword field accessor
// (fn_8006D5F0). Flags: cflags_engine in configure.py (GC/2.7).

struct HalfField {
    char _00[0x14];
    unsigned short value;
};

extern "C" unsigned short fn_8006D5F0(HalfField* self) {
    return self->value;
}
