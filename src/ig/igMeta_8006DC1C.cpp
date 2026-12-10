// Engine unit .text 0x8006DC1C..0x8006DC30: reads a count from a nested
// object and divides it by four (fn_8006DC1C).
// Flags: cflags_engine in configure.py (GC/2.7).

struct Inner {
    char _00[8];
    int count;
};

struct Holder {
    char _00[0x1C];
    Inner* inner;
};

extern "C" int fn_8006DC1C(Holder* self) {
    return self->inner->count / 4;
}
