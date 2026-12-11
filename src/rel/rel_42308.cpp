// REL unit .text 0x42308..0x42378 (inside auto/tu_0418b8): registers two data
// table entries of the global object into the two slots of lbl_1_data_5300.

extern "C" {
extern char lbl_1_data_5300[];
extern void* lbl_1_bss_1ED2C;
void* fn_1_800DC(void*, void*);
void fn_1_4BC60(void*, void*);

int fn_1_42308(void) {
    char* base = lbl_1_data_5300;
    fn_1_4BC60(base + 0x288, fn_1_800DC(lbl_1_bss_1ED2C, base + 0x298));
    fn_1_4BC60(base + 0x2A4, fn_1_800DC(lbl_1_bss_1ED2C, base + 0x2B4));
    return 1;
}
}
