// REL unit .text 0xE92EC..0xE9300: returns the element at index i of the array
// found at +0x10 of the object at +0x20.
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

struct TwinOuter {
    char pad[0x20];     // 0x00
    TwinArray* inner;   // 0x20
};

extern "C" int fn_1_E92EC(TwinOuter* o, int i) {
    return o->inner->items[i];
}
