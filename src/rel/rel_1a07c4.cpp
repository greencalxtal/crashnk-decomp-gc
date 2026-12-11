// REL unit .text 0x1A07C4..0x1A08A0 (inside auto/tu_1a07c4): creates the
// global boot object at lbl_1_bss_4B0A0 (0x14 bytes, a count and a buffer of
// count * 8 bytes chosen by the allocator kind) and returns 1.

extern "C" {
extern void* lbl_1_data_24878;
extern void* lbl_1_data_24868;
extern void* lbl_1_data_24858;
extern void* lbl_1_bss_4B0A0;
void* fn_1_1B8D78(int size);
void* fn_1_1B8D58(int size);
void* fn_1_1B8E40(int size);

int fn_1_1A07C4(int count) {
    if (count > 0) {
        char* obj = (char*)fn_1_1B8D78(0x14);
        if (obj != 0) {
            *(void**)(obj + 8) = &lbl_1_data_24878;
            *(int*)(obj + 0) = count;
            *(int*)(obj + 0xC) = 0;
            switch (*(int*)(obj + 0xC)) {
            case 0:
                *(void**)(obj + 4) = fn_1_1B8D78(count * 8);
                break;
            case 1:
                *(void**)(obj + 4) = fn_1_1B8D58(count * 8);
                break;
            case 2:
                *(void**)(obj + 4) = fn_1_1B8E40(count * 8);
                break;
            }
            *(void**)(obj + 8) = &lbl_1_data_24868;
            *(int*)(obj + 0x10) = 0;
            *(void**)(obj + 8) = &lbl_1_data_24858;
        }
        lbl_1_bss_4B0A0 = obj;
    }
    return 1;
}
}
