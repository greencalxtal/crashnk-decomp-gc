// REL unit .text 0x2020C8..0x202108: releases the object at +0x60 when it is
// non-null, then calls fn_1_1F8B60 on self. Near variant of fn_1_1DD144
// (member at +0x40, other callee).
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
void fn_8005A814(void* self, void* p);
void fn_1_1F8B60(void* self);

void fn_1_2020C8(void* self) {
    void* p = *(void**)((u8*)self + 0x60);
    if (p != 0) fn_8005A814(self, p);
    fn_1_1F8B60(self);
}
}
