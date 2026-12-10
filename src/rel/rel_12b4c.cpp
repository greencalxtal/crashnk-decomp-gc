// REL unit .text 0x12B4C..0x12BA4 (from tu_012b4c).
//
// Releases a global reference-counted handle: decrements the count, calls
// fn_800590E4 when it reaches zero, and clears the global. The same shape as
// rel_1dcfe8, except that the global is cleared even when it was already null
// (the store sits after the if).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct RefObj {
    void** vt;      // 0x00
    u32 rc;         // 0x04
};

extern "C" {
extern RefObj* lbl_1_bss_4684;
void fn_800590E4(RefObj* o);

void fn_1_12B4C(void) {
    RefObj* p = lbl_1_bss_4684;
    if (p != 0) {
        p->rc--;
        if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
    }
    lbl_1_bss_4684 = 0;
}
}
