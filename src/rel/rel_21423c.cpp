// REL unit .text 0x21423C..0x214288: if flag bit 1 is clear, call
// fn_1_2144E4(1) and set the bit.

typedef unsigned int u32;

extern "C" void fn_1_2144E4(int arg);

extern "C" void fn_1_21423C(void* o) {
    u32* flags = (u32*)((char*)o + 8);
    if ((*flags & 2) == 0) {
        fn_1_2144E4(1);
        *flags = (*flags & ~2u) | 2u;
    }
}
