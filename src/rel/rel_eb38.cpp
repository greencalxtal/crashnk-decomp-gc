// REL unit .text 0xEB38..0xEB6C (inside auto/tu_00e768): reset the 0x11xxx
// state block: copy +0x195C to +0x1960, clear +0x1944, take the value at
// *(lbl_1_bss_84C0)+4)+0xC into +0x1954 and clear the byte at +0x1958.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_84C0;

void fn_1_EB38(char* self);
}

void fn_1_EB38(char* self) {
    *(int*)(self + 0x11960) = *(int*)(self + 0x1195C);
    *(int*)(self + 0x11944) = 0;
    *(int*)(self + 0x11954) = *(int*)(*(char**)(*(char**)&lbl_1_bss_84C0 + 4) + 0xC);
    *(unsigned char*)(self + 0x11958) = 0;
}
