// REL unit .text 0x247FFC..0x2480B8: GeometricPrimitive
// factory. If arg1 matches "GeometricPrimitive"
// (fn_1_2526B8), allocates a 0x160 object, stamps its size
// word, initializes it through fn_1_24C8CC(alloc,arg2),
// stamps lbl_1_data_34DCC, registers via fn_1_2419F0,
// zeroes +0x150/+0x154 and bumps lbl_1_data_34DC8.

typedef unsigned char u8;
typedef signed int s32;

extern s32 lbl_1_data_34DC8;
extern char lbl_1_data_34DCC[];
extern char lbl_1_rodata_186A8[];

extern "C" {
void* fn_1_247FFC(void* arg0, void* arg1, void* arg2);
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void fn_1_24C8CC(void* arg0, void* arg1);
void fn_1_2419F0(void* arg0);
}

extern "C" void* fn_1_247FFC(void* arg0, void* arg1, void* arg2) {
    (void)arg0;
    if (fn_1_2526B8(arg1, lbl_1_rodata_186A8) != 0) {
        char* made = (char*)fn_1_236D64(0x160, 0x1A);
        *(s32*)(made + 4) = 0x160;
        if (made != 0) {
            fn_1_24C8CC(made, arg2);
            *(void**)(made + 0) = lbl_1_data_34DCC;
            fn_1_2419F0(made);
            *(void**)(made + 0x150) = 0;
            *(void**)(made + 0x154) = 0;
            lbl_1_data_34DC8 += 1;
        }
        return made;
    }
    return 0;
}
