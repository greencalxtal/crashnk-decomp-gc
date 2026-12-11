// REL unit .text 0x5744C..0x57474 (inside auto/tu_0573d4): signed compare of
// self->0xB0 against the global object's +0x68, returned as a flag.

extern "C" {
extern void* lbl_1_bss_27C0;

int fn_1_5744C(char* self) {
    int a = *(int*)(self + 0xB0);
    int b = *(int*)((char*)lbl_1_bss_27C0 + 0x68);
    return a >= b;
}
}
