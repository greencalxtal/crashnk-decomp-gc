// REL unit .text 0x258E0..0x25924 (auto/tu_0258e0).
// Constructor: runs the base constructor fn_1_168F80, installs the vtable and
// clears one word. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_0258e0.s.
typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_32D8[];
void fn_1_168F80(void* self, void* allocator);

void* fn_1_258E0(void* self, void* allocator) {
    fn_1_168F80(self, allocator);
    *(void**)((char*)self + 4) = lbl_1_data_32D8;
    *(u32*)((char*)self + 0x40) = 0;
    return self;
}
}
