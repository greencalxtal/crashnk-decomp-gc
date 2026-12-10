// REL unit .text 0xC8E68..0xC8EB8 (auto/tu_0c8e68).
// Constructor: forwards six arguments to fn_1_C29F8 (the last one fixed at
// 0x32), installs the vtable and sets one byte. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_0c8e68.s.
extern "C" {
extern char lbl_1_data_119E8[];
void fn_1_C29F8(void* self, void* a, void* b, void* c, void* d, int e);

void* fn_1_C8E68(void* self, void* a, void* b, void* c, void* d) {
    fn_1_C29F8(self, a, b, c, d, 0x32);
    *(void**)((char*)self + 4) = lbl_1_data_119E8;
    *(void**)((char*)self + 0x30) = lbl_1_data_119E8 + 0x10;
    *(unsigned char*)((char*)self + 0x70) = 1;
    return self;
}
}
