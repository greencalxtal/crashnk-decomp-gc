// REL unit .text 0x251C2C..0x251CDC: Spring factory. If
// arg1 matches "Spring" (fn_1_2526B8 with
// lbl_1_rodata_193F0), allocates a 0x104 object, stamps
// its size word, initializes it through
// fn_1_23FCA0(made,arg2), stamps lbl_1_data_35374,
// registers via fn_1_2419F0(made) (1-arg; retail r4 is the
// leftover lis base) and zeroes +0xF4/+0xF8/+0xFC/+0x100.

typedef unsigned char u8;
typedef signed int s32;

extern char lbl_1_data_35374[];
extern char lbl_1_rodata_193F0[];

extern "C" {
void* fn_1_251C2C(void* arg0, void* arg1, void* arg2);
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void* fn_1_23FCA0(void* arg0, void* arg1);
void fn_1_2419F0(void* arg0);
}

extern "C" void* fn_1_251C2C(void* arg0, void* arg1, void* arg2) {
    (void)arg0;
    if (fn_1_2526B8(arg1, lbl_1_rodata_193F0) != 0) {
        char* made = (char*)fn_1_236D64(0x104, 0x1A);
        *(s32*)(made + 4) = 0x104;
        char* obj = made;
        if (made != 0) {
            obj = (char*)fn_1_23FCA0(obj, arg2);
            *(void**)(obj + 0) = lbl_1_data_35374;
            fn_1_2419F0(obj);
            *(void**)(obj + 0xF4) = 0;
            *(void**)(obj + 0xF8) = 0;
            *(void**)(obj + 0xFC) = 0;
            *(void**)(obj + 0x100) = 0;
        }
        return made;
    }
    return 0;
}
