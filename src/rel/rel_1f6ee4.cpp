// REL unit .text 0x1F6EE4 (fn_1_1F6EE4): forward the lbl_1_bss_59A78 value
// and arg0 to fn_1_1F6D4C. Verified against the retail disassembly
// (r5 at the call is the leftover @ha base of the global load).

typedef signed long s32;

extern "C" {
void fn_1_1F6D4C(void* a, void* b);
extern void* lbl_1_bss_59A78;
}

extern "C" s32 fn_1_1F6EE4(void* arg0) {
    fn_1_1F6D4C(lbl_1_bss_59A78, arg0);
    return 1;
}
