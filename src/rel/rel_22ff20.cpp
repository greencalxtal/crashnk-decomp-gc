// main_rel unit .text 0x22FF20-0x22FF74

extern "C" {
void fn_80056B24(void* fn);
void fn_1_22F768();
void fn_1_22F7FC();
void fn_1_22FF94();
extern char* lbl_1_bss_60E40;
extern char* lbl_1_bss_60E48;
}

// Fills the two meta objects' hooks and registers fn_1_22FF94.
extern "C" void fn_1_22FF20() {
    *(void**)(lbl_1_bss_60E48 + 0x40) = (void*)fn_1_22F768;
    *(void**)(lbl_1_bss_60E40 + 0x3C) = (void*)fn_1_22F7FC;
    fn_80056B24((void*)fn_1_22FF94);
}
