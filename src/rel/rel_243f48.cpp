// REL unit .text 0x243F48..0x244000: if arg1 matches
// "Deactivator" (fn_1_2526B8), allocates a 0xF8 object,
// stamps its size word, initializes it through
// fn_1_23FCA0(alloc,arg2), stamps lbl_1_data_34B2C,
// registers via fn_1_2419F0, zeroes +0xF4 and bumps
// lbl_1_data_34B28.

typedef unsigned char u8;
typedef signed int s32;

extern s32 lbl_1_data_34B28;
extern char lbl_1_data_34B2C[];
extern char lbl_1_rodata_18130[];

extern "C" {
void* fn_1_243F48(void* arg0, void* arg1, void* arg2);
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void fn_1_23FCA0(void* arg0, void* arg1);
void fn_1_2419F0(void* arg0);
}

extern "C" void* fn_1_243F48(void* arg0, void* arg1, void* arg2) {
    (void)arg0;
    if (fn_1_2526B8(arg1, lbl_1_rodata_18130) != 0) {
        char* made = (char*)fn_1_236D64(0xF8, 0x1A);
        *(s32*)(made + 4) = 0xF8;
        if (made != 0) {
            fn_1_23FCA0(made, arg2);
            *(void**)(made + 0) = lbl_1_data_34B2C;
            fn_1_2419F0(made);
            *(void**)(made + 0xF4) = 0;
            lbl_1_data_34B28 += 1;
        }
        return made;
    }
    return 0;
}
