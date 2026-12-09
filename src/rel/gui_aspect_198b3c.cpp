// REL unit .text 0x198B3C..0x198BA0: lazily registers the GUI aspect's meta
// object factory and returns the aspect singleton, plus a getter of another
// global pointer. Names are placeholders: only offsets, symbols and callees
// are verified from the retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

struct AspectObj {
    u8 pad0[0x24];
    u32 flags24;   // 0x24
};

extern "C" AspectObj* lbl_1_bss_4A4EC;
extern "C" void* lbl_802426F8;

extern "C" void vv3DGuiAspect_getMetaObject();
extern "C" void fn_80057158(void* factory);

extern "C" AspectObj* fn_1_198B3C() {
    if (lbl_1_bss_4A4EC == 0 || (lbl_1_bss_4A4EC->flags24 & 4) == 0) {
        fn_80057158((void*)vv3DGuiAspect_getMetaObject);
    }
    return lbl_1_bss_4A4EC;
}

extern "C" void* fn_1_198B90() {
    return lbl_802426F8;
}
