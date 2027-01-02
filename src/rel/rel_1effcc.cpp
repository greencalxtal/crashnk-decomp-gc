// REL unit .text 0x1EFFCC..0x1F0054 (fn_1_1EFFCC): for each of the
// objects at +0x230/+0x234 whose +0x80 byte is clear, call
// fn_8012973C with it and the +0x34 sub-object; then slot 0x54 on
// both and fn_8010CE28 on self. Verified against the retail
// disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "ig/ig_vtable_header.h"

typedef unsigned char u8;

struct Byte80Obj {
    u8 pad000[0x80];
    u8 byte80;        // +0x80
};

// Vtable at +0: 19 dummies (0x08..0x50), slot 0x54 is slot54() (this only).
struct Vt54 {
    IG_MWCC_VT_HEADER();
    virtual void d08();
    virtual void d0C();
    virtual void d10();
    virtual void d14();
    virtual void d18();
    virtual void d1C();
    virtual void d20();
    virtual void d24();
    virtual void d28();
    virtual void d2C();
    virtual void d30();
    virtual void d34();
    virtual void d38();
    virtual void d3C();
    virtual void d40();
    virtual void d44();
    virtual void d48();
    virtual void d4C();
    virtual void d50();
    virtual void slot54();
};

struct Self {
    u8 pad00[0x34];
    void* f34;        // +0x34
    u8 pad38[0x230 - 0x38];
    Byte80Obj* f230;  // +0x230
    Byte80Obj* f234;  // +0x234
};

extern "C" {
void fn_8012973C(void* a, void* b);
void fn_8010CE28(void* a);
}

extern "C" void fn_1_1EFFCC(Self* arg0) {
    if (arg0->f230->byte80 == 0)
        fn_8012973C(arg0->f230, arg0->f34);
    if (arg0->f234->byte80 == 0)
        fn_8012973C(arg0->f234, arg0->f34);
    ((Vt54*)arg0->f230)->slot54();
    ((Vt54*)arg0->f234)->slot54();
    fn_8010CE28(arg0);
}
