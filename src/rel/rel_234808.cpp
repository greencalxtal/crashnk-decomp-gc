// REL unit .text 0x234808..0x2348C8: teardown chain installing
// the 33EE0, 33EC4 and 33E84 vtables in turn, calling
// fn_1_2A6B1C(arg0, 1), destroying the +8 subobject through
// fn_1_2321F8, installing the final 3CF0 vtable, then freeing
// through fn_1_236F64 with 0x11 for a positive flag.

typedef unsigned int u32;
typedef signed short s16;

extern char lbl_1_data_33E84[];
extern char lbl_1_data_33EC4[];
extern char lbl_1_data_33EE0[];
extern char lbl_1_data_3CF0[];

extern "C" {
void fn_1_2A6B1C(void* self, int one);
void fn_1_2321F8(void* p, int zero);
void fn_1_236F64(void* p, u32 size, int n);
}

extern "C" void* fn_1_234808(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_33EE0;
        *(void**)(arg0 + 0) = lbl_1_data_33EC4;
        *(void**)(arg0 + 0) = lbl_1_data_33E84;
        fn_1_2A6B1C(arg0_, 1);
        if (arg0 + 8 != 0) {
            fn_1_2321F8(arg0 + 8, 0);
        }
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0x11);
        }
    }
    return arg0_;
}
