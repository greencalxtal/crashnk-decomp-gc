// REL unit .text 0x1E974C..0x1E977C (fn_1_1E974C): call slot 0x60 on
// the object at +0x30. Verified against the retail disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;

struct Vt60 {
    u8 pad000[0x60];
    void (*slot60)(void* self);               // +0x60
};

struct Self {
    u8 pad00[0x30];
    void* f30;        // +0x30
};

extern "C" void fn_1_1E974C(Self* arg0) {
    void* obj = arg0->f30;
    ((Vt60*)*(void***)obj)->slot60(obj);
}
