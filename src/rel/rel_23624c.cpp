// REL unit .text 0x23624C..0x2363C0: fn_1_23624C lazily creates
// the singleton at lbl_1_bss_60EE8 (allocating 0x28 bytes through
// fn_1_236D64 and initialising through fn_1_2362E0, then
// registering it through fn_1_2372CC); fn_1_2362E0 installs the
// vtable chain and the two fn_1_237E44 sub-objects.

typedef unsigned char u8;
typedef signed long s32;

extern void* lbl_1_bss_60EE8;
extern u8 lbl_1_bss_60EEC;
extern char lbl_1_data_34050[];
extern char lbl_1_data_3405C[];
extern char lbl_1_data_34068[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_23624C();
void* fn_1_2362E0(void* arg0);
void* fn_1_236D64(int size, int align);
void fn_1_2372CC(void* obj, void** slot);
void* fn_1_238234(int kind, ...);
void fn_1_237E44(void* obj, void* arg, int one);
}

extern "C" void* fn_1_23624C() {
    if (lbl_1_bss_60EEC == 0) {
        lbl_1_bss_60EEC = 1;
        lbl_1_bss_60EE8 = 0;
    }
    if (lbl_1_bss_60EE8 == 0) {
        void* obj = fn_1_236D64(0x28, 0xB);
        void* result = obj;
        *(s32*)((char*)obj + 4) = 0x28;
        if (result != 0) {
            result = fn_1_2362E0(obj);
        }
        lbl_1_bss_60EE8 = result;
        fn_1_2372CC(result, &lbl_1_bss_60EE8);
    }
    return lbl_1_bss_60EE8;
}

extern "C" void* fn_1_2362E0(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_34068;
    *(void**)(arg0 + 0) = lbl_1_data_3405C;
    *(void**)(arg0 + 0) = lbl_1_data_34050;
    fn_1_237E44(arg0 + 8, fn_1_238234(1, lbl_1_data_3405C, arg0_), 1);
    fn_1_237E44(arg0 + 0x18, fn_1_238234(2), 1);
    return arg0_;
}
