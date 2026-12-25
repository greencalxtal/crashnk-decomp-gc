// REL unit .text 0x250E8..0x2513C (carved from auto/tu_024688).
//
// fn_1_250E8 is a constructor taking self and returning it: it clears the
// byte at +0 and constructs the four 0xA0-byte array elements at +4 with
// fn_1_245F8 as constructor and fn_1_2464C as destructor (fn_80007024, the
// MSL array constructor).  Retail puts the constructor in r4 and the
// destructor in r5.
//
// Reconstructed from the retail disassembly
// (build/GCNE7D/main_rel/asm/auto/tu_024688.s); every call's arguments were
// traced in the asm. Names are local placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Obj {
    u8 field00;  // 0x00
    u8 pad01[3];
    char array04[4 * 0xA0]; // 0x04
};

extern "C" {
void fn_1_2464C(void* p);
void fn_1_245F8(void* p);
void fn_80007024(void* ptr, void (*ctor)(void*), void (*dtor)(void*),
                unsigned int size, unsigned int count);

Obj* fn_1_250E8(Obj* self) {
    self->field00 = 0;
    fn_80007024(self->array04, fn_1_245F8, fn_1_2464C, 0xA0, 4);
    return self;
}
} // extern "C"
