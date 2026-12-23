// REL unit .text 0x178A14..0x178AA4: the four default network addresses.
//
//   fn_1_178A14: sets the port of all four (and of lbl_1_data_1E2B0).
//   fn_1_178A4C: static initializer: 1.0.0.127, 2.0.0.127 (word values),
//     broadcast and any, all on port 0x2FFF. The .ctors word is emitted by
//     the unit's own ctor_ref.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned short u16;
typedef unsigned long u32;

struct NetAddr {
    u32 ip;
    u16 port;
};

extern "C" {
extern NetAddr lbl_1_bss_490A0[4];
extern u16 lbl_1_data_1E2B0;
void fn_1_178A4C();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_178A4C;
#pragma force_active off

extern "C" void fn_1_178A14(u16 port) {
    lbl_1_data_1E2B0 = port;
    lbl_1_bss_490A0[0].port = port;
    lbl_1_bss_490A0[1].port = port;
    lbl_1_bss_490A0[2].port = port;
    lbl_1_bss_490A0[3].port = port;
}

extern "C" void fn_1_178A4C() {
    lbl_1_bss_490A0[0].ip = 0x0100007F;
    lbl_1_bss_490A0[0].port = 0x2FFF;
    lbl_1_bss_490A0[1].ip = 0x0200007F;
    lbl_1_bss_490A0[1].port = 0x2FFF;
    lbl_1_bss_490A0[2].ip = 0xFFFFFFFF;
    lbl_1_bss_490A0[2].port = 0x2FFF;
    lbl_1_bss_490A0[3].ip = 0;
    lbl_1_bss_490A0[3].port = 0x2FFF;
}
