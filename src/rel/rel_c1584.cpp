// REL unit .text 0xC1584..0xC15BC (weapons: bit setter, whole auto unit
// tu_0c1584).
//
// fn_1_C1584 sets (on != 0) or clears bit `bit` of the word at +0xC.
//
// Names are retail symbols; only offsets and call targets are read from
// build/GCNE7D/main_rel/asm/auto/tu_0c1584.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct BitsC1584 {
    u8 pad0[0xC];
    u32 fC;  // 0x0C
};

extern "C" {

void fn_1_C1584(BitsC1584* self, u32 bit, u8 on) {
    if (on != 0) {
        self->fC |= 1u << bit;
    } else {
        self->fC &= ~(1u << bit);
    }
}

}  // extern "C"
