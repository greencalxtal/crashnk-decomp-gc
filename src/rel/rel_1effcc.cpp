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
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;

struct Byte80Obj {
    u8 pad000[0x80];
    u8 byte80;        // +0x80
};

struct Vt54 {
    u8 pad000[0x54];
    void (*slot54)(void* self);               // +0x54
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
    ((Vt54*)*(void***)arg0->f230)->slot54(arg0->f230);
    ((Vt54*)*(void***)arg0->f234)->slot54(arg0->f234);
    fn_8010CE28(arg0);
}
