// REL unit .text 0x1EFE0C..0x1EFE44 (fn_1_1EFE0C): call slot 0x64 on
// the object at +0xC with the object at +8. Verified against the
// retail disassembly.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments verified against the retail disassembly; GC/2.7
// register allocation/scheduling differs (see the fuzzy rows).

typedef unsigned char u8;

struct Vt64 {
    u8 pad000[0x64];
    void (*slot64)(void* self, void* arg);    // +0x64
};

struct Self {
    u8 pad00[8];
    void* f8;         // +0x08
    void* fC;         // +0x0C
};

extern "C" void fn_1_1EFE0C(Self* arg0) {
    void* obj = arg0->fC;
    ((Vt64*)*(void***)obj)->slot64(obj, arg0->f8);
}
