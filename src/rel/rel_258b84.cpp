// REL unit .text 0x258B84..0x258C94: lazy singleton at
// lbl_1_bss_669C4 (guard lbl_1_bss_669C8). Creates a
// 0xC holder stamped 3CF0/34068/35668/3565C, a 0x2B0
// object initialized by fn_1_28F4A8 stored at holder+8,
// primes it with fn_1_290C98(obj, lbl_1_rodata_19CB0),
// publishes the holder and registers it through
// fn_1_2372CC. Returns the holder.

typedef unsigned char u8;
typedef signed char s8;
typedef signed int s32;
typedef float f32;

extern char lbl_1_data_34068[];
extern char lbl_1_data_3565C[];
extern char lbl_1_data_35668[];
extern char lbl_1_data_3CF0[];
extern float lbl_1_rodata_19CB0;
extern void* lbl_1_bss_669C4;
extern s8 lbl_1_bss_669C8;

extern "C" {
void* fn_1_258B84();
void* fn_1_236D64(int size, int align);
void fn_1_28F4A8(void* obj);
void fn_1_290C98(void* obj, f32 val);
void fn_1_2372CC(void* obj, void* arg1);
}

extern "C" void* fn_1_258B84() {
    if (lbl_1_bss_669C8 == 0) {
        lbl_1_bss_669C8 = 1;
        lbl_1_bss_669C4 = 0;
    }
    if (lbl_1_bss_669C4 == 0) {
        char* made = (char*)fn_1_236D64(0xC, 0xB);
        *(s32*)(made + 4) = 0xC;
        if (made != 0) {
            *(void**)(made + 0) = lbl_1_data_3CF0;
            *(void**)(made + 0) = lbl_1_data_34068;
            char* holder = made;
            *(void**)(made + 0) = lbl_1_data_35668;
            *(void**)(made + 0) = lbl_1_data_3565C;
            char* made2 = (char*)fn_1_236D64(0x2B0, 8);
            *(s32*)(made2 + 4) = 0x2B0;
            void* var = made2;
            if (var != 0) {
                fn_1_28F4A8(var);
            }
            *(void**)(holder + 8) = var;
            fn_1_290C98(*(void**)(holder + 8), lbl_1_rodata_19CB0);
        }
        lbl_1_bss_669C4 = made;
        fn_1_2372CC(made, &lbl_1_bss_669C4);
    }
    return lbl_1_bss_669C4;
}
