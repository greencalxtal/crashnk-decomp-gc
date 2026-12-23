// REL unit .text 0x396DC..0x3979C (inside auto/tu_0396dc): one-time setup of
// the boot manager: creates its 0xC-byte child through vtable slot 0x1C of
// self->0, installs the three vtable bases, then flips self->0x158.

extern "C" {
extern void* lbl_1_bss_48F78;
extern void* lbl_1_data_1D70;
extern void* lbl_1_data_1D54;
extern void* lbl_1_data_3F60;
void fn_1_169A48(void*, int);
void fn_1_169A00(void*, void*);

void fn_1_396DC(char* self) {
    if (*(unsigned char*)(self + 0x158) != 0)
        return;
    fn_1_169A48(lbl_1_bss_48F78, 0);
    void* owner = *(void**)self;
    void* tok = lbl_1_bss_48F78;
    char* r = (char*)(*(void* (**)(void*, int))(*(char**)owner + 0x1C))(owner, 0xC);
    if (r != 0) {
        *(void**)r = owner;
        *(void**)(r + 4) = &lbl_1_data_1D70;
        *(unsigned short*)(r + 8) = 1;
        *(void**)(r + 4) = &lbl_1_data_1D54;
        *(void**)(r + 4) = &lbl_1_data_3F60;
    }
    fn_1_169A00(tok, r);
    *(unsigned char*)(self + 0x158) = 1;
}
}
