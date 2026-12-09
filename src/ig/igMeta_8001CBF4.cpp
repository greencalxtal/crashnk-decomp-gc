// Engine unit .text 0x8001CBF4..0x8001CC74: one-time initialisation guard and
// lazy creation of an engine object (1 function). Flags: cflags_engine in
// configure.py (GC/2.7).

extern "C" char lbl_802329CC;
extern "C" void* lbl_802329C8;
extern "C" char lbl_801F0A78[];
extern "C" void* fn_80054328(void* a, void* b, void* c, int size);

extern "C" void* fn_8001CBF4() {
    if (lbl_802329CC == 0) {
        lbl_802329C8 = 0;
        lbl_802329CC = 1;
    }
    if (lbl_802329C8 == 0)
        lbl_802329C8 = fn_80054328(lbl_801F0A78, 0, 0, 0);
    return lbl_802329C8;
}
