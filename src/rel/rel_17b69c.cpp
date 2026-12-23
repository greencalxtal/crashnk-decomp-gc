// REL unit .text 0x17B69C..0x17B6DC (fn_1_17B69C): calls vtable slot
// 0x50 on the object and returns whether its signed result is <= 1.
//
// EQUIVALENT: same size and call; GC/2.7 loads the vtable through r4
// before the slot load into r12 where retail loads both into r12
// (2 words, cf. fn_1_1A7754).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef signed long s32;

typedef s32 (*SlotFn)(void*);

struct Obj {
    void* vt;         // 0x00
};

extern "C" bool fn_1_17B69C(Obj* obj) {
    return ((SlotFn*)obj->vt)[0x14](obj) <= 1;
}
