// Engine unit .text 0x8006DB04..0x8006DB0C: pointer field setter
// (fn_8006DB04). Flags: cflags_engine in configure.py (GC/2.7).

struct Holder {
    char _00[8];
    void* value;
};

extern "C" void fn_8006DB04(Holder* self, void* value) {
    self->value = value;
}
