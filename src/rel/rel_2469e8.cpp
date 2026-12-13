// REL unit .text 0x2469E8..0x246A64: stamps the
// lbl_1_data_34D10 vtable (after lbl_1_data_3CF0), zeroes
// +8/+0xC/+0x10, then appends fn_1_25014C's result through
// fn_1_23A1C8(arg0+8, *(arg0+0x10)+*(arg0+0xC)*4, 1, &local).

typedef signed int s32;

extern char lbl_1_data_34D10[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_2469E8(void* arg0);
void fn_1_23A1C8(void* list, void* entry, int one, s32* out);
s32 fn_1_25014C(void* a, void* b, void* c);
}

extern "C" void* fn_1_2469E8(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_34D10;
    *(void**)(arg0 + 8) = 0;
    *(void**)(arg0 + 0xC) = 0;
    *(void**)(arg0 + 0x10) = 0;
    s32 sp8 = fn_1_25014C(lbl_1_data_34D10, lbl_1_data_34D10, lbl_1_data_3CF0);
    fn_1_23A1C8(arg0 + 8,
                (void*)((char*)*(void**)(arg0 + 0x10) +
                        *(s32*)(arg0 + 0xC) * 4),
                1, &sp8);
    return arg0_;
}
