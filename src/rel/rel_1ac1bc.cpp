// REL unit .text 0x1AC1BC..0x1AC250 (fn_1_1AC1BC): indexed igRef slot
// assignment. If 0 <= idx < 4, addref arg2, release the ref at
// arg0 + idx*4 + 0x7C, store arg2 there and return 1; else return 0.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

extern "C" {
void fn_800590E4(void* p);
}

struct RefObj {
    u32 pad0;
    u32 refs;  // 0x04
};

struct Elem {
    u8 pad0[0x7C];
    RefObj* f7C;  // 0x7C
};

extern "C" s32 fn_1_1AC1BC(void* arg0, s32 arg1, RefObj* arg2) {
    if ((arg1 >= 0) && ((u32)arg1 < 4U)) {
        if (arg2 != 0) {
            arg2->refs = arg2->refs + 1;
        }
        Elem* e = (Elem*)((char*)arg0 + arg1 * 4);
        RefObj* old = e->f7C;
        if (old != 0) {
            old->refs = old->refs - 1;
            if ((old->refs & 0x7FFFFF) == 0) {
                fn_800590E4(old);
            }
        }
        e->f7C = arg2;
        return 1;
    }
    return 0;
}
