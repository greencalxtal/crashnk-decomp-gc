// REL unit .text 0x1E7260..0x1E72D0 (fn_1_1E7260): swap the +0x20
// reference of arg0 for arg1 (addref new, release old). Verified
// against the retail disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Rt {
    void** vt;
    u32 rc;
};

struct Self {
    u8 pad00[0x20];
    Rt* f20;          // +0x20
};

extern "C" void fn_800590E4(void* p);

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

static inline void keepRef(Rt* p) {
    if (p)
        p->rc = p->rc + 1;
}

extern "C" void fn_1_1E7260(Self* arg0, Rt* arg1) {
    keepRef(arg1);
    releaseRef(arg0->f20);
    arg0->f20 = arg1;
}
