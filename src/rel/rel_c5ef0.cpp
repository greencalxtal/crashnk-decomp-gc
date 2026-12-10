// REL unit .text 0xC5EF0..0xC5F68 (auto/tu_0c5ef0).
// Constructor: forwards the first arguments to fn_1_C28D8 with 0x2A and a
// float from the global at lbl_1_bss_3ECF0, installs the vtable pair and
// stores the clamped selector (+0..2, otherwise 0) at 0x70. Reconstructed
// from build/GCNE7D/main_rel/asm/auto/tu_0c5ef0.s.
extern "C" {
extern char lbl_1_data_11808[];
extern char* lbl_1_bss_3ECF0;
void fn_1_C28D8(void* self, void* a, void* b, void* c, int d, float f);

void* fn_1_C5EF0(void* self, void* a, void* b, void* c, int selector) {
    fn_1_C28D8(self, a, b, c, 0x2A, *(float*)(lbl_1_bss_3ECF0 + 0x90));
    *(void**)((char*)self + 4) = lbl_1_data_11808;
    *(void**)((char*)self + 0x30) = lbl_1_data_11808 + 0x10;
    if (selector >= 3 || selector < 0) {
        selector = 0;
    }
    *(int*)((char*)self + 0x70) = selector;
    return self;
}
}
