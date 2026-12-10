// REL unit .text 0x1796B4..0x1796E8 (carved from auto/tu_1796b4).
//
// Predicate: true when the object at self+4 has a type word at its +0xC
// member equal to the global type handle lbl_1_data_1E2C0. Null member or a
// different type gives false.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned long u32;

struct Inner {
    u32 pad00[3];   // 0x00
    u32* field0C;   // 0x0C
};

struct Outer {
    u32 field00;    // 0x00
    Inner* field04; // 0x04
};

extern "C" u32 lbl_1_data_1E2C0;

extern "C" int fn_1_1796B4(Outer* self) {
    int result = 0;
    Inner* inner = self->field04;
    if (inner != 0) {
        if (lbl_1_data_1E2C0 == *inner->field0C)
            result = 1;
    }
    return result;
}
