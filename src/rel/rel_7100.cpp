// REL unit .text 0x7100..0x7134 (carved from auto/tu_006fe4).
//
// Registers fn_1_6FE4 with the number 0xFA and size 0x60 in the object at
// self+8 (fn_8007B464 is the DOL side's registration helper).
//
// Flags (cflags_rel, GC/2.7).

typedef unsigned char u8;

extern "C" void fn_1_6FE4();
extern "C" void fn_8007B464(void* object, int number, int size, void (*callback)());

extern "C" void fn_1_7100(u8* self) {
    fn_8007B464(self + 8, 0xFA, 0x60, fn_1_6FE4);
}
