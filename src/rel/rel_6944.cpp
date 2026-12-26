// REL unit .text 0x6944..0x6980 (carved from auto/tu_006944).
//
// Constructor of the boot object: stores the owner word, clears the lazy-init
// flag and the counters around 0x5DC8, and fills 250 slots (stride 0x60,
// first at 0x50) with 9. The rest of the original TU stays in
// auto/tu_006944.cpp.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

extern "C" {
void* fn_1_6944(u8* self, u32 owner) {
    *(u32*)self = owner;
    self[0x5DC8] = 0;
    *(u32*)(self + 0x5DCC) = 0;
    self[0x5DD0] = 0;
    self[0x5DD8] = 0;
    self[0x5DD9] = 0;
    for (int i = 0; i < 0xFA; i++)
        *(u32*)(self + 0x50 + i * 0x60) = 9;
    return self;
}
}
