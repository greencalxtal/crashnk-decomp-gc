// REL unit .text 0x1F6E48 (fn_1_1F6E48): store fn_1_1F3164 result to the
// lbl_1_bss_59A78 global and forward it with arg1 to fn_1_1F689C.
// Verified against the retail disassembly (r5 at the second call is the
// leftover @ha base of the global store, not an argument).

typedef signed long s32;

extern "C" {
void* fn_1_1F3164(void* arg0);
void fn_1_1F689C(void* a, void* b);
extern void* lbl_1_bss_59A78;
}

extern "C" s32 fn_1_1F6E48(void* arg0, void* arg1) {
    void* v = fn_1_1F3164(arg0);
    lbl_1_bss_59A78 = v;
    fn_1_1F689C(v, arg1);
    return 1;
}
