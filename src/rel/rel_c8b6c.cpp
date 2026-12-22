// REL unit .text 0xC8B6C..0xC8C18 (weapons: constructor).
//
// Base constructor with 0x31, vtable store, then allocates lbl_1_data_119C0
// from the pool at lbl_1_bss_16CB0 into +0x14, clears +0x50, sets the inner
// object's 0xF8 byte and its three 0xEC floats from lbl_1_rodata_15498 and
// configures it with 3.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail (build/GCNE7D/main_rel/asm/auto/tu_0c8b6c.s).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned long u32;

struct Inner {
    unsigned char pad0[0x1C];
    void* unk1C;      // 0x1C
    unsigned char pad20[0xEC - 0x20];
    float fEC;        // 0xEC
    float fF0;        // 0xF0
    float fF4;        // 0xF4
    u8 unkF8;         // 0xF8
};

struct Obj {
    unsigned char pad0[4];
    void* unk4;       // 0x04
    unsigned char pad8[0x14 - 8];
    void* unk14;      // 0x14
    unsigned char pad18[0x50 - 0x18];
    u32 unk50;        // 0x50
};

extern "C" {
extern char lbl_1_data_119D0;
extern char lbl_1_data_119C0;
extern char lbl_1_bss_16CB0;
extern float lbl_1_rodata_15498;
void fn_1_C312C(void* self, void* a, void* b, int n);
void* fn_1_68E30(void* pool, void* desc, int a, void* pool_addr);
void fn_1_184708(void* self, void* arg);
void fn_1_6C160(void* p, int a, int b);

Obj* fn_1_C8B6C(Obj* self, void* a, void* b) {
    Inner* in;
    float f;

    fn_1_C312C(self, a, b, 0x31);
    self->unk4 = &lbl_1_data_119D0;
    self->unk14 = fn_1_68E30(*(void**)&lbl_1_bss_16CB0, &lbl_1_data_119C0, 0, &lbl_1_bss_16CB0);
    self->unk50 = 0;
    f = lbl_1_rodata_15498;
    in = *(Inner**)self->unk14;
    in->unkF8 = 1;
    in->fEC = f;
    in->fF0 = f;
    in->fF4 = f;
    fn_1_184708((void*)in->unk1C, in);
    fn_1_6C160(self->unk14, 3, 0);
    return self;
}
}
