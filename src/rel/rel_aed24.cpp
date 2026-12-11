// REL unit .text 0xAED24..0xAEDB0 (inside auto/tu_0aea30): stores the mode
// argument and a global value into self when the mode guard passes, and sets
// self->0xC to 3 for the menu modes, 1 otherwise.

extern "C" {
extern void* lbl_1_bss_27C0;
extern void* lbl_1_bss_84C0;

void fn_1_AED24(char* self, int v) {
    int ok;
    if (*(int*)((char*)lbl_1_bss_27C0 + 0x124) == 7)
        ok = 0;
    else if (*(int*)(self + 8) == 0 && v != 0)
        ok = 1;
    else
        ok = 0;
    if (!ok)
        return;
    char* q = *(char**)((char*)lbl_1_bss_84C0 + 4);
    *(int*)(self + 0x10) = *(int*)(q + 0xC);
    *(int*)(self + 8) = v;
    if ((unsigned)(v - 0xF) <= 4 || v == 0x14)
        *(int*)(self + 0xC) = 3;
    else
        *(int*)(self + 0xC) = 1;
}
}
