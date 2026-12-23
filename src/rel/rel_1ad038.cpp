// REL unit .text 0x1AD038..0x1AD0B0 (fn_1_1AD038): igRef assignment
// through two pointer slots: addref *arg1, release *arg0, store, return arg0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned int u32;

extern "C" {
void fn_800590E4(void* p);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct RefSlot {
    RefObj* p;  // 0x00
};

extern "C" RefSlot* fn_1_1AD038(RefSlot* arg0, RefSlot* arg1) {
    RefObj* nv = arg1->p;
    if (nv != 0) {
        nv->refs = nv->refs + 1;
    }
    RefObj* old = arg0->p;
    if (old != 0) {
        old->refs = old->refs - 1;
        if ((old->refs & 0x7FFFFF) == 0) {
            fn_800590E4(old);
        }
    }
    arg0->p = nv;
    return arg0;
}
