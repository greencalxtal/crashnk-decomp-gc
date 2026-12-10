// Engine unit .text 0x8006D6A8..0x8006D6B0: pointer field accessor
// (fn_8006D6A8). Flags: cflags_engine in configure.py (GC/2.7).

struct Holder {
    char _00[0x34];
    void* value;
};

extern "C" void* fn_8006D6A8(Holder* self) {
    return self->value;
}
