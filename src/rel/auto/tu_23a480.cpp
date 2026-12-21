// REL unit .text 0x23A480..0x23A4F4 (Havok: serialisation).
//
// fn_1_23A480 clears an array of 0x2C-byte elements: every element (walked
// backwards from data + size*0x2C down to data) runs its three-level vtable
// teardown chain, then the size is reset to 0. Reconstructed from the retail
// disassembly (build/GCNE7D/main_rel/asm/auto/tu_23a480.s); names are local
// placeholders.

typedef unsigned char u8;
typedef unsigned int u32;

struct Elem23A480 {
    void* vt;         // 0x00
    u8 pad04[0x28];   // 0x04..0x2B
};

struct Arr23A480 {
    u8 pad00[4];
    u32 size;          // 0x04
    Elem23A480* data;  // 0x08
};

extern "C" {
extern char lbl_1_data_34258;
extern char lbl_1_data_3CFC;
extern char lbl_1_data_3CF0;
}

extern "C" void fn_1_23A480(Arr23A480* self) {
    Elem23A480* p = self->data + self->size;
    while (p != self->data) {
        p--;
        p->vt = &lbl_1_data_34258;
        p->vt = &lbl_1_data_3CFC;
        p->vt = &lbl_1_data_3CF0;
    }
    self->size = 0;
}
