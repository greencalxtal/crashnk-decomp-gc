// REL unit .text 0x22FF20..0x22FF74: store fn_1_22F768 at +0x40 of
// the object in lbl_1_bss_60E48 and fn_1_22F7FC at +0x3C of the one
// in lbl_1_bss_60E40, then register fn_1_22FF94.

extern "C" {
void fn_80056B24(void* callback);
void fn_1_22F768();
void fn_1_22F7FC();
void fn_1_22FF94();
extern void* lbl_1_bss_60E40;
extern void* lbl_1_bss_60E48;
}

extern "C" void fn_1_22FF20(void) {
    *(void**)((char*)lbl_1_bss_60E48 + 0x40) = (void*)fn_1_22F768;
    *(void**)((char*)lbl_1_bss_60E40 + 0x3C) = (void*)fn_1_22F7FC;
    fn_80056B24((void*)fn_1_22FF94);
}
