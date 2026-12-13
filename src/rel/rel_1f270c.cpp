// REL unit .text 0x1F270C..0x1F2764 (fn_1_1F270C): release the
// reference at +0x44, then call fn_80112FA0 on self. Verified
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
    u8 pad00[0x44];
    Rt* f44;          // +0x44
};

extern "C" {
void fn_800590E4(void* p);
void fn_80112FA0(void* a);
}

static inline void releaseRef(Rt* p) {
    if (!p)
        return;
    p->rc = p->rc - 1;
    if ((p->rc & 0x7FFFFF) == 0)
        fn_800590E4(p);
}

extern "C" void fn_1_1F270C(Self* arg0) {
    releaseRef(arg0->f44);
    fn_80112FA0(arg0);
}
