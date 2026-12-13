// REL unit .text 0x23474C..0x23475C: returns the pointer stored
// at *arg0 advanced by arg1 elements.

typedef signed long s32;

extern "C" s32* fn_1_23474C(s32** arg0, s32 arg1) {
    return *arg0 + arg1;
}
