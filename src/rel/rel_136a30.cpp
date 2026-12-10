// REL unit .text 0x136A30..0x136A8C: arena creation wrapper (1 function).
//
// fn_1_136A30 aligns the base/size pair it is given, runs the arena init
// function on them and records the result twice (lbl_1_bss_48BAC is the
// allocator object other units use; lbl_1_bss_48BB0 sits next to it).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

extern "C" {
extern void* lbl_1_bss_48BAC;
extern void* lbl_1_bss_48BB0;

void* fn_1_136A30(void* (*init)(u32, u32), u32 base, u32 size) {
    u32 off = base & 3;
    size -= off;
    void* p = init((base + 3) & ~3u, size);
    lbl_1_bss_48BAC = p;
    // Retail's ternary has two identical arms; it is what makes mwcc emit the
    // branch (`p ? p : p`), so keep the shape.
    lbl_1_bss_48BB0 = p ? p : p;
    return p;
}
}
