// REL unit .text 0x1789D0..0x178A00 (carved from auto/tu_1789d0).
//
// Two copy routines that fill a record at `out` (u32 at +0, u16 at +4):
//   fn_1_1789D0: stores 0 to the word, then the halfword at lbl_1_data_1E2B0.
//   fn_1_1789E8: copies the word and the halfword at lbl_1_bss_490B8 (+4).
// Reads and writes are typed loads and stores; the GC big-endian layout is
// not reassembled byte by byte.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;

extern "C" {
extern u8 lbl_1_data_1E2B0[];
extern u8 lbl_1_bss_490B8[];

void fn_1_1789D0(u8* out) {
    *(u32*)out = 0;
    *(u16*)(out + 4) = *(u16*)lbl_1_data_1E2B0;
}

void fn_1_1789E8(u8* out) {
    *(u32*)out = *(u32*)lbl_1_bss_490B8;
    *(u16*)(out + 4) = *(u16*)(lbl_1_bss_490B8 + 4);
}
}
