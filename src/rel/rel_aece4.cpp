// REL unit .text 0xAECE4..0xAED24 (inside auto/tu_0aea30): predicate, false
// when the global mode is 7, self->8 is set or the argument is 0.

extern "C" {
extern void* lbl_1_bss_27C0;

int fn_1_AECE4(char* self, int arg) {
    if (*(int*)((char*)lbl_1_bss_27C0 + 0x124) == 7)
        return 0;
    if (*(int*)(self + 8) != 0)
        return 0;
    if (arg == 0)
        return 0;
    return 1;
}
}
