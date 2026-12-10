// REL unit .text 0xC81F0..0xC827C (weapons: constructor).
//
// Base constructor with 0x30, two vtable stores at +4, allocates
// lbl_1_data_11950 from the pool at lbl_1_bss_16CB0 into +0x14 and clears the
// byte at +0xF8 of the allocated object.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c81f0.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x14 - 8];
    void* unk14;      // 0x14
};

struct Inner {
    unsigned char pad0[0xF8];
    u8 unkF8;         // 0xF8
};

extern "C" {
extern char lbl_1_data_11764;
extern char lbl_1_data_1195C;
extern char lbl_1_data_11950;
extern char lbl_1_bss_16CB0;
void fn_1_C312C(void* self, void* a, void* b, int n);
void* fn_1_68E30(void* pool, void* desc, int a, void* pool_addr);

Obj* fn_1_C81F0(Obj* self, void* a, void* b) {
    fn_1_C312C(self, a, b, 0x30);
    self->unk4 = &lbl_1_data_11764;
    self->unk4 = &lbl_1_data_1195C;
    self->unk14 = fn_1_68E30(*(void**)&lbl_1_bss_16CB0, &lbl_1_data_11950, 0, &lbl_1_bss_16CB0);
    ((Inner*)*(void**)self->unk14)->unkF8 = 0;
    return self;
}
}
