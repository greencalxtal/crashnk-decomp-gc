// REL unit .text 0x12F91C..0x12F974 (tu_12cd18).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): one registrar call.
// Forwards the global registry object, a data object and the key to the
// nine-argument registrar fn_1_6DD8.

typedef signed int s32;

extern "C" void fn_1_6DD8(void*, void*, s32, s32, s32, s32, s32, s32, s32);
extern void* lbl_1_bss_E78;
extern char lbl_1_data_176D0;

extern "C" void fn_1_12F91C(s32* key) {
    fn_1_6DD8(lbl_1_bss_E78, &lbl_1_data_176D0, *key, 0, 0, 0, 0, 0, 0);
}
