// REL unit .text 0x242A8C..0x242BD0: stamps the
// lbl_1_data_34A98 vtable (after lbl_1_data_3CF0), zeroes
// +8/+0xC/+0x10, then appends six getter results through
// fn_1_23A1C8(arg0+8, *(arg0+0x10)+*(arg0+0xC)*4, 1, &local).

typedef signed int s32;

extern char lbl_1_data_34A98[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_242A8C(void* arg0);
void fn_1_23A1C8(void* list, void* entry, int one, s32* out);
s32 fn_1_24D228(void* a, void* b, void* c);
s32 fn_1_24DF2C();
s32 fn_1_248E40();
s32 fn_1_2414D0();
s32 fn_1_24ACC8();
s32 fn_1_2523BC();
}

#define APPEND8(getter, slot)                                                  \
    do {                                                                       \
        s32 slot = getter;                                                     \
        fn_1_23A1C8(arg0 + 8,                                                  \
                    (void*)((char*)*(void**)(arg0 + 0x10) +                    \
                            *(s32*)(arg0 + 0xC) * 4),                          \
                    1, &slot);                                                 \
    } while (0)

extern "C" void* fn_1_242A8C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_34A98;
    *(void**)(arg0 + 8) = 0;
    *(void**)(arg0 + 0xC) = 0;
    *(void**)(arg0 + 0x10) = 0;
    APPEND8(fn_1_24D228(lbl_1_data_34A98, lbl_1_data_34A98, lbl_1_data_3CF0),
            sp24);
    APPEND8(fn_1_24DF2C(), sp20);
    APPEND8(fn_1_248E40(), sp1C);
    APPEND8(fn_1_2414D0(), sp18);
    APPEND8(fn_1_24ACC8(), sp14);
    APPEND8(fn_1_2523BC(), sp10);
    return arg0_;
}
