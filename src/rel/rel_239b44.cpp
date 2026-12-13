// REL unit .text 0x239B44..0x239BF4: teardown installing the
// 341E4 vtable, releasing the global at lbl_1_bss_66478 through
// slot 8 when it differs from lbl_1_bss_66474, clearing it,
// calling fn_1_23C698(arg0, 0), then freeing through
// fn_1_236F64 with 0xD for a positive flag.

typedef unsigned int u32;
typedef signed short s16;

extern u32 lbl_1_bss_66474;
extern void* lbl_1_bss_66478;
extern char lbl_1_data_341E4[];

extern "C" {
void fn_1_236F64(void* p, u32 size, int n);
void fn_1_23C698(void* arg0, int zero);
}

extern "C" void* fn_1_239B44(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_341E4;
        if (lbl_1_bss_66474 != (u32)lbl_1_bss_66478) {
            if (lbl_1_bss_66478 != 0) {
                ((void (**)(void*, int))*(void**)lbl_1_bss_66478)[8 / 4](
                    lbl_1_bss_66478, 1);
            }
            lbl_1_bss_66478 = 0;
        }
        fn_1_23C698(arg0_, 0);
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0xD);
        }
    }
    return arg0_;
}
