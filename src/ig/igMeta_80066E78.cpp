// Engine unit .text 0x80066E78..0x80066E80: halfword field accessor
// (fn_80066E78). Flags: cflags_engine in configure.py (GC/2.7).

struct HalfField {
    char _00[8];
    unsigned short value;
};

extern "C" unsigned short fn_80066E78(HalfField* self) {
    return self->value;
}
