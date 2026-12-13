// REL unit .text 0x250810..0x250888 (from tu_250810).
//
// fn_1_250810(ignored, arg1, arg2): if fn_1_2526B8(arg1,
// &rodata_192B0 "RBCollection") != 0 (byte test; r3 slot at entry
// is overwritten by mr r3,r4): alloc = fn_1_236D64(0x114,0x1A);
// *(alloc+4)=0x114; if alloc: return fn_1_250074(alloc) (r4 at
// the call is arg2 pass-through; 250074 reads only r3 - m2c
// dropped the alloc argument). Else (alloc null or name test
// fails) return 0.
//
// EQUIVALENT (docs/EQUIVALENT.md): scheduling differs.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed int s32;

extern "C" {
extern char lbl_1_rodata_192B0[];
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void* fn_1_250074(void* arg0);
}

extern "C" void* fn_1_250810(void* ignored, void* arg1, void* arg2) {
    (void)ignored;
    (void)arg2;
    if (fn_1_2526B8(arg1, lbl_1_rodata_192B0) != 0) {
        void* made = fn_1_236D64(0x114, 0x1A);

        *(s32*)((char*)made + 4) = 0x114;
        if (made != 0) {
            return fn_1_250074(made);
        }
    }
    return 0;
}
