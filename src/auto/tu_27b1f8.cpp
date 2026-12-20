// REL unit .text 0x27B1F8..0x27B204 (inside auto/tu_27b1f8): one leaf
// float getter, retail disassembly:
//     lwz  r3, 0x14(r3)     ; r3 = self->field14 (pointer)
//     lfs  f1, 0x14(r3)     ; f1 = ((Inner*)r3)->float14
//     blr
// Returns the float in f1 (the caller stores it with stfs f1, 0x50(r30)).
//
// Names are local placeholders: only offsets are verified from retail.
// Callers: auto/tu_230be4 (bl at 0x230EE4) and auto/tu_2ab924 (bl at
// 0x2AB93C); both load r3 from a field before the call (the callee reads
// through it).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Inner {
    unsigned char pad0[0x14];  // 0x00
    float field14;             // 0x14
};

struct Outer {
    unsigned char pad0[0x14];  // 0x00
    Inner* field14;            // 0x14
};

extern "C" float fn_1_27B1F8(Outer* self) {
    return self->field14->field14;
}
