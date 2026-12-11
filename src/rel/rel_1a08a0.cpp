// REL unit .text 0x1A08A0..0x1A0970 (inside auto/tu_1a07c4): destroys the
// global boot object at lbl_1_bss_4B0A0: restores the base vtables, frees the
// buffer with the allocator of its kind, frees the object and clears the slot.

extern "C" {
extern void* lbl_1_data_24878;
extern void* lbl_1_data_24868;
extern void* lbl_1_data_24858;
extern void* lbl_1_bss_4B0A0;
void fn_1_1B8DCC(void* p);
void fn_1_1B8E20(void* p);
void fn_1_1B8EB8(void* p);

void fn_1_1A08A0(void) {
    char* obj = (char*)lbl_1_bss_4B0A0;
    if (obj != 0) {
        *(void**)(obj + 8) = &lbl_1_data_24858;
        *(void**)(obj + 8) = &lbl_1_data_24868;
        *(void**)(obj + 8) = &lbl_1_data_24878;
        void* buf = *(void**)(obj + 4);
        if (buf != 0) {
            switch (*(int*)(obj + 0xC)) {
            case 0:
                fn_1_1B8DCC(buf);
                break;
            case 1:
                fn_1_1B8E20(buf);
                break;
            case 2:
                fn_1_1B8EB8(buf);
                break;
            }
            *(void**)(obj + 4) = 0;
        }
        *(void**)(obj + 0) = 0;
        fn_1_1B8DCC(obj);
        lbl_1_bss_4B0A0 = 0;
    }
}
}
