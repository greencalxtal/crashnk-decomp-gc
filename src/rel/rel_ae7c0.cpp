// REL unit .text 0xAE7C0..0xAE878 (auto/tu_0ae7c0).
// Constructor/destructor pair of a small object: install the vtable, register
// with the global at lbl_1_bss_2C320, and on destruction unregister and free
// when the size argument is positive. Reconstructed from
// build/GCNE7D/main_rel/asm/auto/tu_0ae7c0.s.
extern "C" {
extern char lbl_1_data_10E28[];
extern void* lbl_1_bss_2C320;
void fn_1_AE8C4(void* owner, void* self);
void fn_1_AE8D4(void* owner, void* self);
void fn_80006E00(void* self);

void* fn_1_AE7C0(void* self) {
    *(void**)self = lbl_1_data_10E28;
    fn_1_AE8C4(lbl_1_bss_2C320, self);
    return self;
}

void* fn_1_AE80C(void* self, int size) {
    if (self != 0) {
        *(void**)self = lbl_1_data_10E28;
        fn_1_AE8D4(lbl_1_bss_2C320, self);
        if ((short)size > 0) {
            fn_80006E00(self);
        }
    }
    return self;
}
}
