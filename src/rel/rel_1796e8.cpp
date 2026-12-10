// REL unit .text 0x1796E8..0x179734 (carved from auto/tu_1796b4).
//
// When self+4 holds an object whose +0xC word's class equals the global at
// lbl_1_data_1E2C0, returns that object's +0xC word, else null.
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

void* fn_1_1796E8(void* self) {
    void* p = *(void**)((char*)self + 4);
    u8 ok = 0;
    if (p != 0 && lbl_1_data_1E2C0 == *(void**)(*(void**)((char*)p + 0xC)))
        ok = 1;
    if (ok)
        return *(void**)((char*)*(void**)((char*)p + 0xC) + 0xC);
    return 0;
}
}
