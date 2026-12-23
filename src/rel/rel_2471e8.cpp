// REL unit .text 0x2471E8..0x24728C: FastConstraintSolver
// factory. If arg1 matches "FastConstraintSolver"
// (fn_1_2526B8), allocates a 0x108 object, stamps its size
// word, initializes it through fn_1_24319C(alloc,arg2),
// stamps lbl_1_data_34D7C, registers via fn_1_2419F0 and
// zeroes +0x104.

typedef unsigned char u8;
typedef signed int s32;

extern char lbl_1_data_34D7C[];
extern char lbl_1_rodata_18658[];

extern "C" {
void* fn_1_2471E8(void* arg0, void* arg1, void* arg2);
u8 fn_1_2526B8(void* a, void* b);
void* fn_1_236D64(int size, int align);
void fn_1_24319C(void* arg0, void* arg1);
void fn_1_2419F0(void* arg0);
}

extern "C" void* fn_1_2471E8(void* arg0, void* arg1, void* arg2) {
    (void)arg0;
    if (fn_1_2526B8(arg1, lbl_1_rodata_18658) != 0) {
        char* made = (char*)fn_1_236D64(0x108, 0x1A);
        *(s32*)(made + 4) = 0x108;
        if (made != 0) {
            fn_1_24319C(made, arg2);
            *(void**)(made + 0) = lbl_1_data_34D7C;
            fn_1_2419F0(made);
            *(void**)(made + 0x104) = 0;
        }
        return made;
    }
    return 0;
}
