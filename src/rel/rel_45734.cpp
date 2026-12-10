// REL unit .text 0x45734..0x45790 (carved from auto/tu_0456a8).
//
// Readiness test of the global at lbl_1_bss_EA10: true when the +0x67C word
// is set, the +0x6A0 byte is clear and the object at +0x698 is absent or has
// zero +0x1C/+0x20/+0x24 words.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" {
extern char lbl_1_bss_EA10[];

int fn_1_45734() {
    int result = 0;
    if (*(int*)(lbl_1_bss_EA10 + 0x67C) == 0)
        return result;
    if (*(u8*)(lbl_1_bss_EA10 + 0x6A0) != 0)
        return result;
    int* p = *(int**)(lbl_1_bss_EA10 + 0x698);
    if (p != 0) {
        if (p[7] != 0)
            return result;
        if (p[8] != 0)
            return result;
        if (p[9] != 0)
            return result;
    }
    return 1;
}
}
