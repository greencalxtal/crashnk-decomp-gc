// REL unit .text 0x94C10..0x94C48: releases the object at +0x94, then calls
// the second helper on self. Near variant of call_then_self (fn_1_646C8).
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    char pad0[0x94];
    void* f94;
};

extern "C" void fn_1_2910CC(void* p);
extern "C" void fn_1_8B9C8(void* p);

extern "C" void fn_1_94C10(Obj* self) {
    fn_1_2910CC(self->f94);
    fn_1_8B9C8(self);
}
