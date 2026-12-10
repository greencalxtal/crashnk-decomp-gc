// REL unit .text 0xC8498..0xC84F0 (auto/tu_0c8498).
// Constructor: forwards its sixth argument through fn_1_C29F8 (the call's own
// last argument fixed at 0x31), installs the vtable and stores that argument
// at 0x70. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_0c8498.s.
extern "C" {
extern char lbl_1_data_11970[];
void fn_1_C29F8(void* self, void* a, void* b, void* c, void* d, int e);

void* fn_1_C8498(void* self, void* a, void* b, void* c, void* d, void* e) {
    fn_1_C29F8(self, a, b, c, d, 0x31);
    *(void**)((char*)self + 4) = lbl_1_data_11970;
    *(void**)((char*)self + 0x30) = lbl_1_data_11970 + 0x10;
    *(void**)((char*)self + 0x70) = e;
    return self;
}
}
