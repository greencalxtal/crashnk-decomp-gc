// REL unit .text 0x168F80..0x168FC4 (auto/tu_168f80).
// Constructor: runs the base constructor fn_1_168E08, installs the vtable and
// clears a byte field. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_168f80.s.
extern "C" {
extern char lbl_1_data_1E178[];
void fn_1_168E08(void* self, void* allocator);

void* fn_1_168F80(void* self, void* allocator) {
    fn_1_168E08(self, allocator);
    *(void**)((char*)self + 4) = lbl_1_data_1E178;
    *(unsigned char*)((char*)self + 0x3C) = 0;
    return self;
}
}
