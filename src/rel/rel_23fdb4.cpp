// REL unit .text 0x23FDB4..0x240040: stamps the
// lbl_1_data_348F0 vtable (after lbl_1_data_3CF0), zeroes
// +8/+0xC/+0x10, then appends eight getter results through
// fn_1_23A1C8(arg0+8, *(arg0+0x10)+*(arg0+0xC)*4, 1, &local).

typedef signed int s32;

extern char lbl_1_data_348F0[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_23FDB4(void* arg0);
void fn_1_23A1C8(void* list, void* entry, int one, s32* out);
s32 fn_1_243EBC(void* a, void* b, void* c);
s32 fn_1_251BA0();
s32 fn_1_2466A8();
s32 fn_1_243AB0();
s32 fn_1_2407C8();
s32 fn_1_24B924();
s32 fn_1_24715C();
s32 fn_1_249F90();
}

#define APPEND8(getter, slot)                                                  \
    do {                                                                       \
        s32 slot = getter;                                                     \
        fn_1_23A1C8(arg0 + 8,                                                  \
                    (void*)((char*)*(void**)(arg0 + 0x10) +                    \
                            *(s32*)(arg0 + 0xC) * 4),                          \
                    1, &slot);                                                 \
    } while (0)

extern "C" void* fn_1_23FDB4(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_348F0;
    *(void**)(arg0 + 8) = 0;
    *(void**)(arg0 + 0xC) = 0;
    *(void**)(arg0 + 0x10) = 0;
    APPEND8(fn_1_243EBC(lbl_1_data_348F0, lbl_1_data_348F0, lbl_1_data_3CF0),
            sp24);
    APPEND8(fn_1_251BA0(), sp20);
    APPEND8(fn_1_2466A8(), sp1C);
    APPEND8(fn_1_243AB0(), sp18);
    APPEND8(fn_1_2407C8(), sp14);
    APPEND8(fn_1_24B924(), sp10);
    APPEND8(fn_1_24715C(), spC);
    APPEND8(fn_1_249F90(), sp8);
    return arg0_;
}
