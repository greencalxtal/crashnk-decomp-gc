// REL unit .text 0x1E85A8..0x1E861C (fn_1_1E85A8): forward either the
// object's four words at +0xC..+0x18 (when its +0x1C byte is set) or
// the defaults (lbl_1_bss_56BA0 value and the lbl_1_data_2A3B0 table)
// to fn_800E6224 with arg1 and a zero second argument. Verified
// against the retail disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

struct Obj85 {
    u8 pad00[0xC];
    u32 fC;           // +0x0C
    u32 f10;          // +0x10
    u32 f14;          // +0x14
    u32 f18;          // +0x18
    u8 byte1C;        // +0x1C
};

extern "C" {
void fn_800E6224(void* a, s32 b, u32 c, u32 d, u32 e, u32 f);
extern u32 lbl_1_bss_56BA0;
extern u32 lbl_1_data_2A3B0[];
}

extern "C" void fn_1_1E85A8(Obj85* arg0, void* arg1) {
    if (arg0->byte1C != 0) {
        fn_800E6224(arg1, 0, arg0->fC, arg0->f10, arg0->f14, arg0->f18);
        return;
    }
    fn_800E6224(arg1, 0, lbl_1_bss_56BA0, lbl_1_data_2A3B0[0], lbl_1_data_2A3B0[1], lbl_1_data_2A3B0[2]);
}
