// REL unit .text 0xE9428..0xE9438: loads the word at +0x10 and returns the
// element at index i.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#pragma force_active on

struct TwinArray {
    char pad[0x10];     // 0x00
    int* items;         // 0x10
};

extern "C" int fn_1_E9428(TwinArray* s, int i) {
    return s->items[i];
}
