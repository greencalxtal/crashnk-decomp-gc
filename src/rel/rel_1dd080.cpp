// REL unit .text 0x1DD080..0x1DD10C (VV rendering: subsystem setup).
//
// The rest of the original TU stays in auto/tu_1dce6c.cpp. Types and names
// are local placeholders: only offsets and call targets are verified from
// retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct RefObj {
    void** vt;      // 0x00
    u32 rc;         // 0x04
};

struct Ctx {
    u32 pad0;
    u32 unk4;       // 0x04
    u32 unk8;       // 0x08
};

extern "C" {
extern u8* lbl_1_bss_730;
extern Ctx lbl_1_bss_54DF0;
extern RefObj* lbl_1_bss_549F8;
void* fn_80100948(void* p);
void fn_801361BC(void* a, void* b, void* cb);
void fn_800590E4(RefObj* o);
void fn_1_1DDCDC();
}

extern "C" {
void fn_1_1DD080(void) {
    lbl_1_bss_54DF0.unk4 = 0xFFFF;
    lbl_1_bss_54DF0.unk8 = 0xFFFF;
    RefObj* p = (RefObj*)fn_80100948(*(void**)(lbl_1_bss_730 + 0x80));
    RefObj** slot = &p;
    fn_801361BC(*slot, lbl_1_bss_549F8, fn_1_1DDCDC);
    if (*slot != 0) {
        (*slot)->rc--;
        if (((*slot)->rc & 0x7FFFFF) == 0) fn_800590E4(*slot);
    }
}
}
