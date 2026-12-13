// REL unit .text 0x24524C..0x245344: fn_1_24524C resolves
// the rigidbody attached to the display light through
// fn_1_254C64 (chain arg0+8 -> +0xF0 -> +0xF0, key
// arg0+0xC), stores it at +0xF4 and copies its +0x100 word
// into the light's +0x6C; fn_1_2452B8 stamps 34C0C, frees
// +0xC, stamps 34BFC then 3CF0 and frees the object.

typedef signed short s16;

extern char lbl_1_data_34BFC[];
extern char lbl_1_data_34C0C[];
extern char lbl_1_data_3CF0[];
extern char lbl_1_rodata_183F8[];

extern "C" {
void fn_1_24524C(void* arg0);
void* fn_1_2452B8(void* arg0, s16 arg1);
void* fn_1_254C64(void* a, void* b);
void fn_1_2417DC(void* msg);
void fn_1_236D24(void* p);
void fn_1_236F64(void* arg0, void* sizeWord, int align);
}

extern "C" void fn_1_24524C(void* arg0_) {
    char* arg0 = (char*)arg0_;
    void* temp =
        fn_1_254C64(*(void**)(*(char**)(*(char**)(arg0 + 8) + 0xF0) + 0xF0),
                    *(void**)(arg0 + 0xC));
    *(void**)(*(char**)(arg0 + 8) + 0xF4) = temp;
    if (temp != 0) {
        char* light = *(char**)(*(char**)(arg0 + 8) + 0xF8);
        *(void**)(light + 0x6C) = *(void**)((char*)temp + 0x100);
        return;
    }
    fn_1_2417DC(lbl_1_rodata_183F8);
}

extern "C" void* fn_1_2452B8(void* arg0_, s16 arg1) {
    char* arg0 = (char*)arg0_;
    if (arg0_ != 0) {
        *(void**)(arg0 + 0) = lbl_1_data_34C0C;
        fn_1_236D24(*(void**)(arg0 + 0xC));
        int temp_cr0_eq = arg0_ == 0;
        if (temp_cr0_eq == 0) {
            *(void**)(arg0 + 0) = lbl_1_data_34BFC;
            if (temp_cr0_eq == 0) {
                *(void**)(arg0 + 0) = lbl_1_data_3CF0;
            }
        }
        if (arg1 > 0) {
            fn_1_236F64(arg0_, *(void**)(arg0 + 4), 0x1A);
        }
    }
    return arg0_;
}
