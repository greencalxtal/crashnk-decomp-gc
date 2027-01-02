// REL unit .text 0x1039C8..0x103AC4 (inside auto/tu_103858): flushes the two
// object arrays when the owner is flagged, or pushes a value into the ring
// buffer otherwise, then resets the handle at self->0x294->0x1C->0x10->4 and
// marks self->0x2F8.

extern "C" {
extern int lbl_1_data_15AEC;
void fn_1_106EE4(void*);
void fn_1_108620(void*);
void fn_1_214160(char*);
void fn_1_214288(char*);

void fn_1_1039C8(char* self) {
    if (*(unsigned*)(*(char**)(self + 0x294) + 8) & 2) {
        for (int i = 0; i < *(int*)(self + 0x2B4); i++)
            fn_1_106EE4(*(void**)(*(char**)(self + 0x2AC) + i * 4));
        for (int i = 0; i < *(int*)(self + 0x2CC); i++)
            fn_1_108620(*(void**)(*(char**)(self + 0x2C8) + i * 4));
    } else {
        char* q = *(char**)(self + 0x2A8);
        *(int*)(*(char**)(q + 4) + *(int*)(q + 0x10) * 4) = lbl_1_data_15AEC;
        *(unsigned*)(q + 0x10) = (*(unsigned*)(q + 0x10) + 1) % *(unsigned*)(q + 8);
    }
    char* r = *(char**)(*(char**)(*(char**)(self + 0x294) + 0x1C) + 0x10);
    r = *(char**)(r + 4);
    fn_1_214160(r);
    fn_1_214288(r);
    *(unsigned char*)(self + 0x2F8) = 1;
}
}
