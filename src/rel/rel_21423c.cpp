// REL unit .text 0x21423C..0x214288: enters state input 1 once: advances the
// state at +0x10 through fn_1_2144E4 and sets flag bit 0x2 at +0x8.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef unsigned int u32;

extern "C" void fn_1_2144E4(int* self, int index);

extern "C" void fn_1_21423C(int* self) {
    if ((self[2] & 2) == 0) {
        fn_1_2144E4(self, 1);
        self[2] = (self[2] & ~2) | 2;
    }
}
