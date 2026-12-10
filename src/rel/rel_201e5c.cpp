// REL unit .text 0x201E5C..0x201EDC: VV rendering subsystem setup.
//
// Clears two words of a global context to 0xFFFF, registers a callback with
// the render context, and releases the returned reference-counted object when
// its count drops to zero. The same shape as fn_1_1DD080 (rel_1dd080.cpp)
// with a null argument to fn_80100948 and different globals.
//
// Names are local placeholders: only offsets, symbols and call targets are
// verified from retail.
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

struct Ctx {
    u32 pad0;
    u32 unk4;       // 0x04
    u32 unk8;       // 0x08
};

extern "C" {
extern Ctx lbl_1_bss_5B9FC;
extern RefObj* lbl_1_bss_5B998;
void* fn_80100948(void* p);
void fn_801361BC(void* a, void* b, void* cb);
void fn_800590E4(RefObj* o);
void fn_1_202DD0();
}

extern "C" {
void fn_1_201E5C(void) {
    lbl_1_bss_5B9FC.unk4 = 0xFFFF;
    lbl_1_bss_5B9FC.unk8 = 0xFFFF;
    RefObj* p = (RefObj*)fn_80100948(0);
    RefObj** slot = &p;
    fn_801361BC(*slot, lbl_1_bss_5B998, fn_1_202DD0);
    if (*slot != 0) {
        (*slot)->rc--;
        if (((*slot)->rc & 0x7FFFFF) == 0) fn_800590E4(*slot);
    }
}
}
