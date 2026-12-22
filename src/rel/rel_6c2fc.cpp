// REL unit .text 0x6C2FC..0x6C33C (inside auto/tu_06c198): converts
// fn_1_18419C(self->0->0x1C) to double, scales it and truncates back to u32.

extern "C" {
long long fn_1_18419C(void*, void*);
double __cvt_sll_dbl(long long);
unsigned long long __cvt_dbl_usll(double);
extern double lbl_1_rodata_14868;

unsigned fn_1_6C2FC(char* self, void* a2) {
    long long v = fn_1_18419C(*(void**)(*(char**)self + 0x1C), a2);
    return (unsigned)(unsigned long long)((double)v * lbl_1_rodata_14868);
}
}
