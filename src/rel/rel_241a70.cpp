// REL unit .text 0x241A70..0x241B54: destructor. Stamps
// lbl_1_data_349B0, frees +0x14 through fn_1_236D24, calls
// fn_1_2528AC(arg0+0xE0,-1), stamps 33EC4 then 33E84,
// fn_1_2A6B1C(arg0,1), fn_1_2321F8(arg0+8,0) under triple
// (arg0+8) null checks, stamps lbl_1_data_3CF0 and frees
// through fn_1_236F64 when arg1 > 0.

typedef signed short s16;

extern char lbl_1_data_349B0[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33E84[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_241A70(void* arg0, s16 arg1);
void fn_1_236D24(void* p);
void fn_1_2528AC(void* a, int n);
void fn_1_2A6B1C(void* arg0, int one);
void fn_1_2321F8(void* a, int zero);
void fn_1_236F64(void* arg0, void* sizeWord, int n);
}

extern "C" void* fn_1_241A70(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_349B0;
        if (*(void**)(arg0 + 0x14) != 0) {
            fn_1_236D24(*(void**)(arg0 + 0x14));
        }
        fn_1_2528AC(arg0 + 0xE0, -1);
        int temp_cr0_eq = arg0_ == 0;
        if (temp_cr0_eq == 0) {
            *(void**)(arg0 + 0) = lbl_1_data_33EC4;
            if (temp_cr0_eq == 0) {
                *(void**)(arg0 + 0) = lbl_1_data_33E84;
                fn_1_2A6B1C(arg0_, 1);
                if ((arg0 + 8) != 0 && (arg0 + 8) != 0 && (arg0 + 8) != 0) {
                    fn_1_2321F8(arg0 + 8, 0);
                }
                if (arg0_ != 0) {
                    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x1A);
        }
    }
    return arg0_;
}
