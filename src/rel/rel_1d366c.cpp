// REL unit .text 0x1D366C..0x1D36D8 (inside auto/tu_1d32b4): releases the
// singleton at lbl_1_bss_51FCC and resets its slot and the data float.

extern "C" {
extern void* lbl_1_bss_51FCC;
extern float lbl_1_data_278F0;
extern float lbl_1_rodata_17274;
void fn_800590E4(void*);

void fn_1_1D366C(void) {
    void* obj = lbl_1_bss_51FCC;
    if (obj != 0) {
        volatile int* count = (int*)((char*)obj + 4);
        *count = *count - 1;
        if ((*count & 0x7FFFFF) == 0)
            fn_800590E4(obj);
    }
    lbl_1_bss_51FCC = 0;
    *(float*)&lbl_1_data_278F0 = *(float*)&lbl_1_rodata_17274;
}
}
