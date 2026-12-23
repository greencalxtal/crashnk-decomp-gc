// REL unit .text 0x2481AC..0x248220: lazy attach. When the
// +0xEC byte is clear and arg1 is nonzero, detaches the
// +0xF4 object from *lbl_1_bss_66474 (fn_1_23A750), attaches
// it to arg1 (fn_1_23A71C), sets the byte; returns +0xF4.

typedef unsigned char u8;
typedef signed int s32;

extern void* lbl_1_bss_66474;

extern "C" {
s32 fn_1_2481AC(void* arg0, void* arg1);
void fn_1_23A750(void* list, void* obj);
void fn_1_23A71C(void* list, void* obj);
}

extern "C" s32 fn_1_2481AC(void* arg0_, void* arg1) {
    char* arg0 = (char*)arg0_;
    if (*(u8*)(arg0 + 0xEC) == 0 && arg1 != 0) {
        fn_1_23A750(lbl_1_bss_66474, *(void**)(arg0 + 0xF4));
        fn_1_23A71C(arg1, *(void**)(arg0 + 0xF4));
        *(u8*)(arg0 + 0xEC) = 1;
    }
    return *(s32*)(arg0 + 0xF4);
}
