// REL unit .text 0x1254..0x12A0 (carved from auto/tu_00105c).
//
// Swaps the engine-context slot lbl_802334E4 for the manager's 0x7C word,
// runs the two dependent steps and restores the old value. The rest of the
// original TU stays in auto/tu_00105c.cpp.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" {
extern u32 lbl_802334E4;
void fn_1_12C1C(u32* slot);
void fn_1_1DA1F4(int v);

void fn_1_1254(void* mgr, void* unused) {
    (void)unused;
    u32 old = lbl_802334E4;
    lbl_802334E4 = *(u32*)((char*)mgr + 0x7C);
    fn_1_12C1C(&lbl_802334E4);
    fn_1_1DA1F4(1);
    lbl_802334E4 = old;
}
}
