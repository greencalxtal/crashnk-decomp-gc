// REL unit .text 0x169810..0x16981C: stores a byte at
// *(self+4) + 4.
// Names are placeholders: only the offsets are verified from the
// retail code.
typedef unsigned char u8;
typedef signed char s8;

struct Rel169810Inner {
    u8 pad0[4];
    u8 f4;
};

struct Rel169810Obj {
    u8 pad0[4];
    Rel169810Inner* f4;
};

extern "C" void fn_1_169810(Rel169810Obj* self, s8 arg1) {
    self->f4->f4 = (u8)arg1;
}
