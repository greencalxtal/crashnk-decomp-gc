// REL unit .text 0xE104..0xE174 (inside auto/tu_00e768): compare a limit taken
// from the frame state with +0x20; on a smaller limit reset +0x18, notify and
// arm +0x14, then remember the limit.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

extern "C" {
extern char* lbl_1_bss_84C0;

void fn_1_E384(char* self);

void fn_1_E104(char* self);
}

void fn_1_E104(char* self) {
    unsigned int limit = *(unsigned int*)(*(char**)(*(char**)&lbl_1_bss_84C0 + 0x10) + 0xC);
    if (limit < *(unsigned int*)(self + 0x20)) {
        *(int*)(self + 0x18) = 0;
        fn_1_E384(self);
        *(int*)(self + 0x14) = 1;
        *(unsigned char*)(self + 0x1D) = 0;
    }
    *(unsigned int*)(self + 0x20) = limit;
}
