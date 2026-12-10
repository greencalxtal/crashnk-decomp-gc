// Engine unit .text 0x8006C978..0x8006C980: pointer field setter
// (fn_8006C978). Flags: cflags_engine in configure.py (GC/2.7).

struct Holder {
    char _00[8];
    void* value;
};

extern "C" void fn_8006C978(Holder* self, void* value) {
    self->value = value;
}
