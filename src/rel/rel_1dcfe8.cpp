// REL unit .text 0x1DCFE8..0x1DD040 (VV rendering: release a global handle).
//
// The rest of the original TU stays in auto/tu_1dce6c.cpp. Types and names
// are local placeholders: only offsets and call targets are verified from
// retail.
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
extern RefObj* lbl_1_bss_54DE0;
void fn_800590E4(RefObj* o);

void fn_1_1DCFE8(void) {
    RefObj* p = lbl_1_bss_54DE0;
    if (p != 0) {
        p->rc--;
        if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        lbl_1_bss_54DE0 = 0;
    }
}
}
