// REL unit .text 0x23A480..0x23A4F4: walks the 0x2C-stride
// entry array at arg0+8 backwards (count at arg0+4), resetting
// each entry's vtable chain (34258, then 3CFC, then 3CF0), then
// clears the count.

typedef unsigned int u32;
typedef signed long s32;

extern char lbl_1_data_34258[];
extern char lbl_1_data_3CFC[];
extern char lbl_1_data_3CF0[];

extern "C" {
void fn_1_23A480(void* arg0);
}

extern "C" void fn_1_23A480(void* arg0_) {
    char* arg0 = (char*)arg0_;
    char* begin = *(char**)(arg0 + 8);
    char* end = begin + *(s32*)(arg0 + 4) * 0x2C;
    char* p = end;
    if (p > begin) {
        do {
            p -= 0x2C;
            if (p != 0) {
                *(void**)(p + 0) = lbl_1_data_34258;
                *(void**)(p + 0) = lbl_1_data_3CFC;
                *(void**)(p + 0) = lbl_1_data_3CF0;
            }
        } while (p > begin);
    }
    *(s32*)(arg0 + 4) = 0;
}
