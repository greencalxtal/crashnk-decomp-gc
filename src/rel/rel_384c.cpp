// REL unit .text 0x384C..0x38F0 (carved from auto/tu_00384c).
//
//   fn_1_384C  reset callback: when fn_80180584() is non-zero, sets the byte
//              pointed to by lbl_1_bss_734 to 1
//   fn_1_3888  maps the state word at this+0xA70 to a string pointer in the
//              data table at lbl_1_data_488+0x710..0x724
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_00384c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" {
extern u8* lbl_1_bss_734;
extern char lbl_1_data_488[];
int fn_80180584();

void fn_1_384C() {
    if (fn_80180584() != 0)
        *lbl_1_bss_734 = 1;
}

const char* fn_1_3888(void* self) {
    const char* base = lbl_1_data_488;
    switch (*(int*)((char*)self + 0xA70)) {
    default: return base + 0x710;
    case 1: return base + 0x714;
    case 4: return base + 0x718;
    case 5: return base + 0x71C;
    case 3: return base + 0x720;
    case 2: return base + 0x724;
    }
}
}
