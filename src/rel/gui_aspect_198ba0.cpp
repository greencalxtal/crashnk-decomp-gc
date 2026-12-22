// REL unit .text 0x198BA0..0x198C6C: builds a GUI aspect component from the
// aspect singleton, lazily creating one cached sub-object. Names are
// placeholders: only offsets, symbols and callees are verified from the
// retail code.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

extern "C" void* lbl_1_bss_4A4EC;
extern "C" u8 lbl_1_data_23150[];
extern "C" void* lbl_802422C8;
extern "C" void* lbl_802329D0;

extern "C" void* fn_80056B18(void* object);
extern "C" void fn_800566BC(void* a, void* b, int c);
extern "C" void* fn_80056674(void* a, void* b);
extern "C" void* fn_800575B0(void* a);
extern "C" void fn_80056738(void* a, void* b, void* c, void* d, void* e);

extern "C" void fn_1_198BA0() {
    void* a = lbl_1_bss_4A4EC;
    u8* d = lbl_1_data_23150;
    void* x = fn_80056B18(a);
    fn_800566BC(a, d + 0x18, 1);
    void* q = fn_80056674(a, x);
    if (lbl_802422C8 == 0) {
        lbl_802422C8 = fn_800575B0(*(void**)((char*)lbl_802329D0 + 0x34));
    }
    *(void**)((char*)q + 0x38) = lbl_802422C8;
    *((u8*)q + 0x34) = 1;
    fn_80056738(a, d + 0x28, d + 0x2c, d + 0x30, x);
}
