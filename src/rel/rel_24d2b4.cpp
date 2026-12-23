// REL unit .text 0x24D2B4..0x24D3CC: PointToPoint factory.
// If arg1 matches "PointToPoint" (18D40) or
// "FatPointToPoint" (18E2C) via fn_1_2526B8, allocates a
// 0x100 object, stamps its size word, runs
// fn_1_242978(alloc,arg2), stamps lbl_1_data_35164,
// fn_1_2419F0(alloc) (1-arg), zeroes +0xFC/+0xF4/+0xF8
// and returns it; otherwise returns 0.

typedef unsigned char u8;
typedef signed int s32;

extern char lbl_1_data_35164[];
extern char lbl_1_rodata_18D40[];
extern char lbl_1_rodata_18E2C[];

extern "C" {
void* fn_1_24D2B4(void* arg0, void* arg1, void* arg2);
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void fn_1_242978(void* self, void* arg);
void fn_1_2419F0(void* self);
}

extern "C" void* fn_1_24D2B4(void* arg0, void* arg1, void* arg2) {
    (void)arg0;
    if (fn_1_2526B8(arg1, lbl_1_rodata_18D40) != 0) {
        char* made = (char*)fn_1_236D64(0x100, 0x1A);
        *(s32*)(made + 4) = 0x100;
        if (made != 0) {
            fn_1_242978(made, arg2);
            *(void**)(made + 0) = lbl_1_data_35164;
            fn_1_2419F0(made);
            *(void**)(made + 0xFC) = 0;
            *(void**)(made + 0xF4) = 0;
            *(void**)(made + 0xF8) = 0;
        }
        return made;
    }
    if (fn_1_2526B8(arg1, lbl_1_rodata_18E2C) != 0) {
        char* made = (char*)fn_1_236D64(0x100, 0x1A);
        *(s32*)(made + 4) = 0x100;
        if (made != 0) {
            fn_1_242978(made, arg2);
            *(void**)(made + 0) = lbl_1_data_35164;
            fn_1_2419F0(made);
            *(void**)(made + 0xFC) = 0;
            *(void**)(made + 0xF4) = 0;
            *(void**)(made + 0xF8) = 0;
        }
        return made;
    }
    return 0;
}
