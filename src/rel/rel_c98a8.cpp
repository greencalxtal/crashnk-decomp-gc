// REL unit .text 0xC98A8..0xC98F8 (auto/tu_0c98a8).
// Constructor: forwards six arguments to fn_1_C29F8 (the last one fixed at
// 0x2C), installs the vtable and clears one word. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_0c98a8.s.
typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_11A68[];
void fn_1_C29F8(void* self, void* a, void* b, void* c, void* d, int e);

void* fn_1_C98A8(void* self, void* a, void* b, void* c, void* d) {
    fn_1_C29F8(self, a, b, c, d, 0x2C);
    *(void**)((char*)self + 4) = lbl_1_data_11A68;
    *(void**)((char*)self + 0x30) = lbl_1_data_11A68 + 0x10;
    *(u32*)((char*)self + 0x70) = 0;
    return self;
}
}
