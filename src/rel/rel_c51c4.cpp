// REL unit .text 0xC51C4..0xC522C (auto/tu_0c51c4).
// Constructor: calls fn_1_C28D8 with the float constant from
// lbl_1_rodata_15400 and 0x2F in the last integer slot, installs the vtable
// and clears 0x74. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_0c51c4.s.
typedef unsigned int u32;

extern "C" {
extern char lbl_1_data_11790[];
extern float lbl_1_rodata_15400[];
void fn_1_C28D8(void* self, void* a, void* b, void* c, int d, float f);

void* fn_1_C51C4(void* self, void* a, void* b, void* c, void* d) {
    fn_1_C28D8(self, a, b, c, 0x2F, lbl_1_rodata_15400[0]);
    *(void**)((char*)self + 4) = lbl_1_data_11790;
    *(void**)((char*)self + 0x30) = lbl_1_data_11790 + 0x10;
    *(void**)((char*)self + 0x70) = d;
    *(u32*)((char*)self + 0x74) = 0;
    return self;
}
}
