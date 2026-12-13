// REL unit .text 0x22F7BC..0x22F7FC: store fn_1_22F7FC at +0x3C of
// the object in lbl_1_bss_60E40 and register fn_1_22F868.

extern "C" {
void fn_80056B24(void* callback);
void fn_1_22F868();
void fn_1_22F7FC();
extern void* lbl_1_bss_60E40;
}

extern "C" void fn_1_22F7BC() {
    *(void**)((char*)lbl_1_bss_60E40 + 0x3C) = (void*)fn_1_22F7FC;
    fn_80056B24((void*)fn_1_22F868);
}
