// REL unit .text 0x103AC4..0x103B9C (inside auto/tu_103858): the reverse
// operation of fn_1_1039C8: clears self->0x2F8, flushes the two object arrays
// when the owner is flagged, or pushes the other value into the ring buffer.

extern "C" {
extern int lbl_1_data_15AF0;
void fn_1_106F40(void*);
void fn_1_108680(void*);

void fn_1_103AC4(char* self) {
    *(unsigned char*)(self + 0x2F8) = 0;
    if (*(unsigned*)(*(char**)(self + 0x294) + 8) & 2) {
        for (int i = 0; i < *(int*)(self + 0x2B4); i++)
            fn_1_106F40(*(void**)(*(char**)(self + 0x2AC) + i * 4));
        for (int i = 0; i < *(int*)(self + 0x2CC); i++)
            fn_1_108680(*(void**)(*(char**)(self + 0x2C8) + i * 4));
    } else {
        char* q = *(char**)(self + 0x2A8);
        *(int*)(*(char**)(q + 4) + *(int*)(q + 0x10) * 4) = lbl_1_data_15AF0;
        *(int*)(q + 0x10) = (int)((unsigned)(*(int*)(q + 0x10) + 1) % *(unsigned*)(q + 8));
    }
}
}
