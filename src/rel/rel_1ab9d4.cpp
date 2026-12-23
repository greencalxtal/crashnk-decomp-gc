// REL unit .text 0x1AB9D4..0x1ABA44 (fn_1_1AB9D4): igRef assignment into
// the slot at arg0+0x3C: addref arg1, release the old slot, store.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;

extern "C" {
void fn_800590E4(void* p);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Obj {
    u8 pad0[0x3C];
    RefObj* f3C;  // 0x3C
};

extern "C" void fn_1_1AB9D4(Obj* arg0, RefObj* arg1) {
    if (arg1 != 0) {
        arg1->refs = arg1->refs + 1;
    }
    RefObj* old = arg0->f3C;
    if (old != 0) {
        old->refs = old->refs - 1;
        if ((old->refs & 0x7FFFFF) == 0) {
            fn_800590E4(old);
        }
    }
    arg0->f3C = arg1;
}
