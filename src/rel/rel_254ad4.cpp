// REL unit .text 0x254AD4..0x254B5C: hash-gated factory.
// If arg1 matches lbl_1_rodata_199F8 (fn_1_2526B8),
// allocates 0xF8, stamps size at +4, initializes through
// fn_1_248288(made,arg2), stamps lbl_1_data_35440 at +0
// and returns made; otherwise returns null.

typedef unsigned char u8;
typedef signed int s32;

extern char lbl_1_rodata_199F8[];
extern char lbl_1_data_35440[];

extern "C" {
void* fn_1_254AD4(void* arg0, void* arg1, void* arg2);
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void fn_1_248288(void* made, void* arg);
}

extern "C" void* fn_1_254AD4(void* arg0, void* arg1, void* arg2) {
    if (fn_1_2526B8(arg1, lbl_1_rodata_199F8) != 0) {
        char* made = (char*)fn_1_236D64(0xF8, 0x1A);
        *(s32*)(made + 4) = 0xF8;
        if (made != 0) {
            fn_1_248288(made, arg2);
            *(void**)(made + 0) = lbl_1_data_35440;
        }
        return made;
    }
    return 0;
}
