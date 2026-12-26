// REL unit .text 0xA01A8..0xA01CC (auto/tu_0a01a8).
// Small constructor: stores the owner and a data table address, clears three
// words. Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_0a01a8.s.
typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_FFF8[];

struct Obj {
    void* owner;   // 0x00
    void* table;   // 0x04
    u32 a;         // 0x08
    u32 b;         // 0x0C
    u32 c;         // 0x10
};

void* fn_1_A01A8(Obj* self, void* owner) {
    self->owner = owner;
    self->table = lbl_1_data_FFF8;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    return self;
}
}
