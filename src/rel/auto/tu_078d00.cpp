// main_rel unit .text 0x78D00-0x78D08
//
// Forwards to fn_1_78CC4 with the base minus 4.
extern "C" void fn_1_78CC4(void* self);

extern "C" void fn_1_78D00(void* p) {
    fn_1_78CC4((char*)p - 4);
}
