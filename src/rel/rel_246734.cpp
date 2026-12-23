// REL unit .text 0x246734..0x2467D8: Drag factory. If
// arg1 matches "Drag" (fn_1_2526B8), allocates a 0xF8
// object, stamps its size word, initializes it through
// fn_1_23FCA0(alloc,arg2), stamps lbl_1_data_34C84,
// registers via fn_1_2419F0 and zeroes +0xF4.

typedef unsigned char u8;
typedef signed int s32;

extern char lbl_1_data_34C84[];
extern char lbl_1_rodata_185F0[];

extern "C" {
void* fn_1_246734(void* arg0, void* arg1, void* arg2);
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void fn_1_23FCA0(void* arg0, void* arg1);
void fn_1_2419F0(void* arg0);
}

extern "C" void* fn_1_246734(void* arg0, void* arg1, void* arg2) {
    (void)arg0;
    if (fn_1_2526B8(arg1, lbl_1_rodata_185F0) != 0) {
        char* made = (char*)fn_1_236D64(0xF8, 0x1A);
        *(s32*)(made + 4) = 0xF8;
        if (made != 0) {
            fn_1_23FCA0(made, arg2);
            *(void**)(made + 0) = lbl_1_data_34C84;
            fn_1_2419F0(made);
            *(void**)(made + 0xF4) = 0;
        }
        return made;
    }
    return 0;
}
