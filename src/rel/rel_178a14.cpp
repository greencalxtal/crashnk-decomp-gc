// REL unit .text 0x178A14..0x178AA4, .ctors 0x59C..0x5A0,
// .bss 0x490A0..0x490C0:
//   fn_1_178A14 stores its short argument into lbl_1_data_1E2B0 and
//     into the +4 halfword of each of the four 8-byte .bss entries.
//   The TU static initializer (at 0x178A4C, named by the .ctors word)
//     constructs those four entries with f0 = 0x0100007F, 0x0200007F,
//     -1, 0 and f4 = 0x2FFF each. The entries are four separate static
//     objects, which is what makes mwcc emit the initializer with the
//     same direct stores and the per-entry address registers.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned short u16;
typedef unsigned int u32;

extern u16 lbl_1_data_1E2B0;

struct Entry {
    u32 f0;           // 0x00
    u16 f4;           // 0x04
    u16 pad6;         // 0x06
    Entry(u32 a, u16 b) : f0(a), f4(b) {}
};

Entry lbl_1_bss_490A0(0x0100007F, 0x2FFF);
Entry lbl_1_bss_490A8(0x0200007F, 0x2FFF);
Entry lbl_1_bss_490B0(0xFFFFFFFF, 0x2FFF);
Entry lbl_1_bss_490B8(0, 0x2FFF);

extern "C" void fn_1_178A14(short value) {
    lbl_1_data_1E2B0 = (u16)value;
    lbl_1_bss_490A0.f4 = (u16)value;
    lbl_1_bss_490A8.f4 = (u16)value;
    lbl_1_bss_490B0.f4 = (u16)value;
    lbl_1_bss_490B8.f4 = (u16)value;
}
