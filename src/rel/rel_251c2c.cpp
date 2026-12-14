// REL unit .text 0x251C2C..0x251CDC (from tu_251c2c).
//
// fn_1_251C2C(ignored, arg1, arg2): if fn_1_2526B8(arg1,
// &rodata_193F0 "Spring") != 0 (r3 becomes arg1 via mr r3,r4):
// made = fn_1_236D64(0x104,0x1A); *(made+4)=0x104; if made:
// fn_1_23FCA0(made, arg2) (r3 is made, r4 is arg2 - m2c dropped
// the made argument), *(made+0)=&35374 vtable, fn_1_2419F0(made)
// (r3 is made via mr r3,r29), zero +0xF4/+0xF8/+0xFC/+0x100.
// Return made (or 0 when the name test fails; made itself when
// alloc returns null - beq path keeps r31=made).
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
extern char lbl_1_rodata_193F0[];
extern char lbl_1_data_35374[];
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void fn_1_23FCA0(void* arg0, void* arg1);
void fn_1_2419F0(void* arg0);
}

extern "C" void* fn_1_251C2C(void* ignored, void* arg1, void* arg2) {
    (void)ignored;
    if (fn_1_2526B8(arg1, lbl_1_rodata_193F0) != 0) {
        void* made = fn_1_236D64(0x104, 0x1A);

        *(s32*)((char*)made + 4) = 0x104;
        if (made != 0) {
            fn_1_23FCA0(made, arg2);
            *(void**)made = lbl_1_data_35374;
            fn_1_2419F0(made);
            *(void**)((char*)made + 0xF4) = 0;
            *(void**)((char*)made + 0xF8) = 0;
            *(void**)((char*)made + 0xFC) = 0;
            *(void**)((char*)made + 0x100) = 0;
        }
        return made;
    }
    return 0;
}
