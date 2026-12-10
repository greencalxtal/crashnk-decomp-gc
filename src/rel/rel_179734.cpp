// REL unit .text 0x179734..0x179780 (carved from auto/tu_1796b4).
//
// Twin of fn_1_1796E8 returning the object's +8 word instead of +0xC.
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
extern void* lbl_1_data_1E2C0;

void* fn_1_179734(void* self) {
    void* p = *(void**)((char*)self + 4);
    u8 ok = 0;
    if (p != 0 && lbl_1_data_1E2C0 == *(void**)(*(void**)((char*)p + 0xC)))
        ok = 1;
    if (ok)
        return *(void**)((char*)*(void**)((char*)p + 0xC) + 8);
    return 0;
}
}
