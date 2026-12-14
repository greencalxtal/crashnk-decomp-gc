// REL unit .text 0x27AFE0..0x27B1B0 region:
// fn_1_27AFE0 deleting dtor: vt 36344 at +0, slot
// 0x8(temp,1) on *(arg0+0x14) when non-null, vt
// 33EC4 then 33E84, fn_1_2A6B1C(arg0,1),
// fn_1_2321F8(arg0+8,0), vt 3CF0, and
// fn_1_236F64(arg0,*(arg0+4),0x13) for s16 flag>0.
// fn_1_27B0C8/fn_1_27B13C forward each entry of
// arg1's +0x290 list (count +0x28C) with
// *(arg0+0x14) to fn_1_2696A8/fn_1_2698A4.

typedef short s16;
typedef signed int s32;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_36344[];
extern char lbl_1_data_3CF0[];

typedef void (*Slot8Fn)(void* self, s32 arg);

extern "C" {
void* fn_1_27AFE0(void* arg0, s16 arg1);
void fn_1_27B0C8(void* arg0, void* arg1);
void fn_1_27B13C(void* arg0, void* arg1);
void fn_1_2696A8(void* arg0, void* arg1);
void fn_1_2698A4(void* arg0, void* arg1);
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* ptr, s32 size, s32 align);
}

extern "C" void* fn_1_27AFE0(void* arg0, s16 arg1) {
    char* obj = (char*)arg0;
    if (arg0 != 0) {
        void* temp;
        *(void**)obj = lbl_1_data_36344;
        temp = *(void**)(obj + 0x14);
        if (temp != 0) {
            ((Slot8Fn*)(*(char**)temp))[2](temp, 1);
        }
        *(void**)obj = lbl_1_data_33EC4;
        *(void**)obj = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0, 1);
        fn_1_2321F8(obj + 8, 0);
        *(void**)obj = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0, *(s32*)(obj + 4), 0x13);
        }
    }
    return arg0;
}

extern "C" void fn_1_27B0C8(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    s32 i;
    for (i = 0; i < *(s32*)(arg1 + 0x28C); i++) {
        fn_1_2696A8(*(void**)(arg0 + 0x14),
                    *(void**)(*(char**)(arg1 + 0x290) + i * 4));
    }
}

extern "C" void fn_1_27B13C(void* arg0_, void* arg1_) {
    char* arg0 = (char*)arg0_;
    char* arg1 = (char*)arg1_;
    s32 i;
    for (i = 0; i < *(s32*)(arg1 + 0x28C); i++) {
        fn_1_2698A4(*(void**)(arg0 + 0x14),
                    *(void**)(*(char**)(arg1 + 0x290) + i * 4));
    }
}
