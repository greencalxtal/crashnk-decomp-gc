// REL unit .text 0x2591C8..0x25927C: destructor chain.
// When arg0 is non-null: stamps lbl_1_data_3565C,
// calls slot +0x8 on *(arg0+8) with 1 when present,
// then stamps lbl_1_data_35668, lbl_1_data_34068 and
// lbl_1_data_3CF0 at +0 under nested arg0!=0 tests (one
// cmplwi in retail). For s16 arg1 > 0 frees through
// fn_1_236F64(arg0, *(arg0+4), 0xB). Returns arg0.

typedef signed short s16;

extern char lbl_1_data_34068[];
extern char lbl_1_data_3565C[];
extern char lbl_1_data_35668[];
extern char lbl_1_data_3CF0[];

typedef void (*SlotOneFn)(void* self, int one);

extern "C" {
void* fn_1_2591C8(void* arg0, s16 arg1);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" void* fn_1_2591C8(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_3565C;
        if (*(void**)(arg0 + 8) != 0) {
            char* obj = *(char**)(arg0 + 8);
            ((SlotOneFn*)(*(char**)obj))[2](obj, 1);
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_35668;
            if (arg0 != 0) {
                *(void**)(arg0 + 0) = lbl_1_data_34068;
                if (arg0 != 0) {
                    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
                }
            }
        }
    }
    if (arg1 > 0) {
        fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0xB);
    }
    return arg0_;
}
