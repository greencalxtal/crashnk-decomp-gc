// REL unit .text 0x236448..0x2364F4: teardown chain installing
// the 34050/3405C/34068/3CF0 vtables, resetting the +0x18 and
// +8 sub-objects through fn_1_237E68 with -1, then freeing
// through fn_1_236F64 with 0xB for a positive flag.

typedef unsigned int u32;
typedef signed short s16;

extern char lbl_1_data_34050[];
extern char lbl_1_data_3405C[];
extern char lbl_1_data_34068[];
extern char lbl_1_data_3CF0[];

extern "C" {
void fn_1_237E68(void* obj, int minus1);
void fn_1_236F64(void* p, u32 size, int n);
}

extern "C" void* fn_1_236448(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0 != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_34050;
        fn_1_237E68(arg0 + 0x18, -1);
        fn_1_237E68(arg0 + 8, -1);
        *(void**)(arg0 + 0) = lbl_1_data_3405C;
        *(void**)(arg0 + 0) = lbl_1_data_34068;
        *(void**)(arg0 + 0) = lbl_1_data_3CF0;
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(u32*)(arg0 + 4), 0xB);
        }
    }
    return arg0_;
}
