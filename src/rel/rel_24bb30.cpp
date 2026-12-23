// REL unit .text 0x24BB30..0x24BB84: constructor.
// Runs fn_1_241B54(self), stores the lbl_1_data_35048
// vtable at +0, arg1 at +0xF0, 0 at +0xF4, returns self.

extern char lbl_1_data_35048[];

extern "C" {
void* fn_1_24BB30(void* arg0, void* arg1);
void fn_1_241B54(void* self);
}

extern "C" void* fn_1_24BB30(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    fn_1_241B54(arg0_);
    *(void**)(arg0 + 0) = lbl_1_data_35048;
    *(void**)(arg0 + 0xF0) = arg1;
    *(void**)(arg0 + 0xF4) = 0;
    return arg0_;
}
