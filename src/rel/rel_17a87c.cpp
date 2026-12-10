// REL unit .text 0x17A87C..0x17A8E4 (auto/tu_17a87c).
// Installs a callback: saves the old handler from the context global, stores
// fn_1_17A8E4 in its slot, and records self plus a zero in the bss block.
// Reconstructed from build/GCNE7D/main_rel/asm/auto/tu_17a87c.s.
typedef unsigned int u32;

extern "C" {
extern void* lbl_80232F98;
extern char lbl_1_bss_49158[];
extern void fn_1_17A8E4(void);
void fn_1_17A62C(void* self);

void fn_1_17A87C(void* self) {
    void* ctx;
    fn_1_17A62C(self);
    ctx = lbl_80232F98;
    *(void**)(lbl_1_bss_49158 + 0x24) = *(void**)((char*)ctx + 0x3C);
    *(void**)((char*)ctx + 0x3C) = (void*)fn_1_17A8E4;
    *(void**)(lbl_1_bss_49158 + 0x28) = self;
    *(u32*)(lbl_1_bss_49158 + 0x2C) = 0;
}
}
