// main_rel unit .text 0x7881C-0x78824
//
// Forwards to fn_1_78728 with the base minus 4.
extern "C" void fn_1_78728(void* self);

extern "C" void fn_1_7881C(void* p) {
    fn_1_78728((char*)p - 4);
}
