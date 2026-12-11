// REL unit .text 0xDF1A0..0xDF238 (weapons: last function of auto unit
// tu_0deac0; the rest stays in auto/tu_0deac0).
//
// fn_1_DF1A0 copies the mode fields of the descriptor at arg1 into self after
// fn_1_D1C78(self, arg1): the four bytes at arg1+0xE8..+0xEB to self+0xA0, +0xA1,
// +0xA2 and +0xA4, self+0x90 = (arg1+0xE4 == 1) (retail subfic/cntlzw/srwi),
// the u16 at *(arg1+0xD0)+0xA to self+0xA6 when that flag is set, and
// self+0xA3 = (arg1+0xE4 == 2).
//
// Names are retail symbols; offsets and call targets are from
// build/GCNE7D/main_rel/asm/auto/tu_0deac0.s.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned short u16;

extern "C" {

void fn_1_D1C78(char* self, char* desc);

void fn_1_DF1A0(char* self, char* desc) {
    u32 mode;

    fn_1_D1C78(self, desc);
    *(u8*)(self + 0xA0) = *(u8*)(desc + 0xE8);
    *(u8*)(self + 0xA1) = *(u8*)(desc + 0xE9);
    *(u8*)(self + 0xA2) = *(u8*)(desc + 0xEA);
    *(u8*)(self + 0xA4) = *(u8*)(desc + 0xEB);
    mode = *(u32*)(desc + 0xE4);
    *(u8*)(self + 0x90) = (mode == 1);
    if (*(u8*)(self + 0x90) != 0)
        *(u16*)(self + 0xA6) = *(u16*)(*(char**)(desc + 0xD0) + 0xA);
    *(u8*)(self + 0xA3) = (mode == 2);
}

}  // extern "C"
