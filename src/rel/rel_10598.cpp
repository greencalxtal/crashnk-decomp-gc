// REL unit .text 0x10598..0x105C0: assigns a reference-counted pointer from
// the holder at arg1+8 and bumps its count (leaf, no frame).
//
// Names are local placeholders: only offsets are verified from retail.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Ref;

struct Inner {
    char pad0[4];
    Ref* f4;
};

struct Holder {
    char pad0[4];
    void* f4;
    Inner* f8;
};

struct Ref {
    void** vt;
    int rc;
};

extern "C" void fn_1_10598(Ref** out, Holder* h) {
    *out = h->f8->f4;
    if (*out != 0) {
        (*out)->rc++;
    }
}
