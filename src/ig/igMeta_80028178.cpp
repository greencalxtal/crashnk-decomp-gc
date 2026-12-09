// Engine unit .text 0x80028178..0x800281E8: one-time initialisation of the
// engine subsystems (1 function). Flags: cflags_engine in configure.py
// (GC/2.7).

extern "C" char lbl_80232B49;
extern "C" unsigned char lbl_80232B48;
extern "C" void fn_8006FE08();
extern "C" void fn_8007017C();
extern "C" void fn_800705B4();
extern "C" void fn_800324C0();
extern "C" void fn_800231E0();

extern "C" void fn_80028178() {
    if (lbl_80232B49 == 0) {
        lbl_80232B48 = 0;
        lbl_80232B49 = 1;
    }
    if (lbl_80232B48 == 0) {
        lbl_80232B48 = 1;
        fn_8006FE08();
        fn_8007017C();
        fn_800705B4();
        fn_800324C0();
        fn_800231E0();
    }
}
