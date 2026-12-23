// REL unit .text 0x2494E8..0x249570: Inline factory. If
// arg1 matches "Inline" (fn_1_2526B8), allocates a 0xF8
// object, stamps its size word, initializes it through
// fn_1_248288(alloc,arg2) and stamps lbl_1_data_34EC0.

typedef unsigned char u8;
typedef signed int s32;

extern char lbl_1_data_34EC0[];
extern char lbl_1_rodata_18998[];

extern "C" {
void* fn_1_2494E8(void* arg0, void* arg1, void* arg2);
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void fn_1_248288(void* arg0, void* arg1);
}

extern "C" void* fn_1_2494E8(void* arg0, void* arg1, void* arg2) {
    (void)arg0;
    if (fn_1_2526B8(arg1, lbl_1_rodata_18998) != 0) {
        char* made = (char*)fn_1_236D64(0xF8, 0x1A);
        *(s32*)(made + 4) = 0xF8;
        if (made != 0) {
            fn_1_248288(made, arg2);
            *(void**)(made + 0) = lbl_1_data_34EC0;
        }
        return made;
    }
    return 0;
}
