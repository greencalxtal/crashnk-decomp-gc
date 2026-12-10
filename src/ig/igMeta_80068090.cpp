// Engine unit .text 0x80068090..0x800680A0: pointer field boolean test
// (fn_80068090). Flags: cflags_engine in configure.py (GC/2.7).

struct Holder {
    char _00[0x24];
    void* value;
};

extern "C" int fn_80068090(Holder* self) {
    return self->value ? 1 : 0;
}
