// REL unit .text 0x714B4..0x71520: registers the three entries of the table at
// lbl_1_data_E178 (+8, +0x10, +0x18) on self with ids 0, 1, 2; returns 1.
// Same instructions as fn_1_6EC20 (auto/tu_06ec20.cpp).

extern "C" {
extern unsigned char lbl_1_data_E178[];
void fn_1_184068(void* self, void* entry, int id);

int fn_1_714B4(void*, void* self) {
    unsigned char* tbl = lbl_1_data_E178;
    fn_1_184068(self, tbl + 0x8, 0);
    fn_1_184068(self, tbl + 0x10, 1);
    fn_1_184068(self, tbl + 0x18, 2);
    return 1;
}
}
