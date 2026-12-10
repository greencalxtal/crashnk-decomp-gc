// REL unit .text 0xC7618..0xC76A4 (weapons: constructor).
//
// Base constructor with 0x2B, two vtable stores at +4, then allocates
// lbl_1_data_118D8 from the pool at lbl_1_bss_16CB0 into +0x14 and initialises
// it.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c7618.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x14 - 8];
    void* unk14;      // 0x14
};

extern "C" {
extern char lbl_1_data_11764;
extern char lbl_1_data_118E8;
extern char lbl_1_data_118D8;
extern char lbl_1_bss_16CB0;
void fn_1_C312C(void* self, void* a, void* b, int n);
void* fn_1_68E30(void* pool, void* desc, int a, void* pool_addr);
void fn_1_6C160(void* p, int a, int b);

Obj* fn_1_C7618(Obj* self, void* a, void* b) {
    fn_1_C312C(self, a, b, 0x2B);
    self->unk4 = &lbl_1_data_11764;
    self->unk4 = &lbl_1_data_118E8;
    self->unk14 = fn_1_68E30(*(void**)&lbl_1_bss_16CB0, &lbl_1_data_118D8, 0, &lbl_1_bss_16CB0);
    fn_1_6C160(self->unk14, 0, 0);
    return self;
}
}
