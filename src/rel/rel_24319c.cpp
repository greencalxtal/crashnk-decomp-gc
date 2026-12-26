// REL unit .text 0x24319C..0x2431E8: calls fn_1_23FCA0(arg0),
// stamps lbl_1_data_34AA8 at +0 and zeroes +0xF4/+0xF8/+0xFC.

extern char lbl_1_data_34AA8[];

extern "C" {
void* fn_1_24319C(void* arg0, void* arg1);
void fn_1_23FCA0(void* arg0, void* arg1);
}

extern "C" void* fn_1_24319C(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_23FCA0(arg0_, arg1);
    *(void**)(arg0 + 0) = lbl_1_data_34AA8;
    *(void**)(arg0 + 0xF4) = 0;
    *(void**)(arg0 + 0xF8) = 0;
    *(void**)(arg0 + 0xFC) = 0;
    return arg0_;
}
