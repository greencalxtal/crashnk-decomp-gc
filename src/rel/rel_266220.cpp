// REL unit .text 0x266220..0x2663B0: destructor.
// Stamps lbl_1_data_3612C at +0 and the sub-vtable at
// +8, walks the cursor at +0x28 to arg0+0x20 through
// fn_1_23A7E4, slot+0x8 call on *(arg0+0x2C) with 1,
// container destroys at +0x30/+0x1C under the retail
// addic tests when *(arg0+0x34)/*(arg0+0x20) are set,
// base stamps at +8 (33E84 via fn_1_2A6B1C, fn_1_2321F8
// on arg0+0x10, back to 3CF0), vtable chain
// 360FC/34068/3CF0 at +0, and fn_1_236F64 free for
// s16 arg1 > 0. Returns arg0.

typedef signed short s16;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_34068[];
extern char lbl_1_data_360FC[];
extern char lbl_1_data_3612C[];
extern char lbl_1_data_3CF0[];

typedef void (*SlotOneFn)(void* self, int one);

extern "C" {
void* fn_1_266220(void* arg0, s16 arg1);
void fn_1_23A7E4(void** cursor);
void fn_1_266E50(void* owner, void* node);
void fn_1_266D50(void* owner, void* node);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* self, int zero);
void fn_1_236F64(void* p, void* a, int flag);
}

extern "C" void* fn_1_266220(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_3612C;
        *(void**)(arg0 + 8) = lbl_1_data_3612C + 0xC;
        void* cursor = *(void**)(arg0 + 0x28);
        while (cursor != arg0 + 0x20) {
            fn_1_23A7E4(&cursor);
        }
        void* temp = *(void**)(arg0 + 0x2C);
        if (temp != 0) {
            ((SlotOneFn*)(*(char**)temp))[2](temp, 1);
        }
        if (arg0 + 0x30 != 0) {
            if (arg0 + 0x30 != 0) {
                if (arg0 + 0x30 != 0) {
                    if (*(void**)(arg0 + 0x34) != 0) {
                        fn_1_266E50(arg0 + 0x30, *(void**)(arg0 + 0x34));
                    }
                }
            }
        }
        if (arg0 + 0x1C != 0) {
            if (arg0 + 0x1C != 0) {
                if (arg0 + 0x1C != 0) {
                    if (*(void**)(arg0 + 0x20) != 0) {
                        fn_1_266D50(arg0 + 0x1C, *(void**)(arg0 + 0x20));
                    }
                }
            }
        }
        if (arg0 + 8 != 0) {
            *(void**)(arg0 + 8) = lbl_1_data_33E84;
            fn_1_2A6B1C(arg0 + 8, 1);
            if (arg0 + 0x10 != 0) {
                if (arg0 + 0x10 != 0) {
                    if (arg0 + 0x10 != 0) {
                        fn_1_2321F8(arg0 + 0x10, 0);
                    }
                }
            }
            if (arg0 + 8 != 0) {
                *(void**)(arg0 + 8) = lbl_1_data_3CF0;
            }
        }
        if (arg0 != 0) {
            *(void**)(arg0 + 0) = lbl_1_data_360FC;
            if (arg0 != 0) {
                *(void**)(arg0 + 0) = lbl_1_data_34068;
                if (arg0 != 0) {
                    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
                }
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x13);
        }
    }
    return arg0_;
}
