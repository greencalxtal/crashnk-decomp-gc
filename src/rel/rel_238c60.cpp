// REL unit .text 0x238C60..0x238D88: fn_1_238C60 lazily creates
// the singleton at lbl_1_bss_65388 (0xC bytes through
// fn_1_236D64, initialised by fn_1_238CF4, registered through
// fn_1_2372CC); fn_1_238CF4 installs the vtable chain, clears
// +8 and allocates the 0xC-byte head through fn_80006E4C.

typedef unsigned int u32;
typedef signed long s32;

extern void* lbl_1_bss_65388;
extern unsigned char lbl_1_bss_6538C;
extern char lbl_1_data_34068[];
extern char lbl_1_data_34198[];
extern char lbl_1_data_341A4[];
extern char lbl_1_data_3CF0[];

extern "C" {
void* fn_1_238C60();
void* fn_1_238CF4(void* arg0);
void* fn_1_236D64(int size, int align);
void fn_1_2372CC(void* obj, void** slot);
void* fn_80006E4C(int size, void* a, void* b, void* c);
}

extern "C" void* fn_1_238C60() {
    if (lbl_1_bss_6538C == 0) {
        lbl_1_bss_6538C = 1;
        lbl_1_bss_65388 = 0;
    }
    if (lbl_1_bss_65388 == 0) {
        void* obj = fn_1_236D64(0xC, 0xB);
        void* result = obj;
        *(s32*)((char*)obj + 4) = 0xC;
        if (result != 0) {
            result = fn_1_238CF4(obj);
        }
        lbl_1_bss_65388 = result;
        fn_1_2372CC(result, &lbl_1_bss_65388);
    }
    return lbl_1_bss_65388;
}

extern "C" void* fn_1_238CF4(void* arg0_) {
    char* arg0 = (char*)arg0_;
    *(void**)(arg0 + 0) = lbl_1_data_3CF0;
    *(void**)(arg0 + 0) = lbl_1_data_34068;
    *(void**)(arg0 + 0) = lbl_1_data_341A4;
    *(void**)(arg0 + 0) = lbl_1_data_34198;
    *(void**)(arg0 + 8) = 0;
    void* head = fn_80006E4C(0xC, lbl_1_data_34198, lbl_1_data_341A4, arg0_);
    if (head != 0) {
        *(s32*)((char*)head + 0) = 0;
        *(s32*)((char*)head + 4) = 0;
        *(u32*)((char*)head + 8) = 0x80000000;
    }
    *(void**)(arg0 + 8) = head;
    return arg0_;
}
