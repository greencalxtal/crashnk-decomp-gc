// REL unit .text 0x24B074..0x24B0D0: constructor.
// Runs fn_1_241B54(self), stores the lbl_1_data_34FA4
// vtable at +0 and arg1 at +0xF0, runs fn_1_2419F0(self)
// (1-arg; the r4 vtable HA part at the call is a leftover)
// and fn_1_2F1758(self+0x100), returns self.

extern char lbl_1_data_34FA4[];

extern "C" {
void* fn_1_24B074(void* arg0, void* arg1);
void fn_1_241B54(void* self);
void fn_1_2419F0(void* self);
void fn_1_2F1758(void* self);
}

extern "C" void* fn_1_24B074(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_241B54(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_34FA4;
    *(void**)(arg0 + 0xF0) = arg1;
    fn_1_2419F0(arg0_);
    fn_1_2F1758(arg0 + 0x100);
    return arg0_;
}
