// REL unit .text 0x6B418..0x6B550: queue the resources of a set of racers
// through fn_1_6B550.
//
// Names are local placeholders: only offsets and call targets are verified
// from retail.

typedef int s32;

extern "C" {
extern char* lbl_1_bss_B834;
extern char* lbl_1_bss_28B0;
extern void* lbl_1_bss_1ED2C;
extern char* lbl_1_bss_27C0;
void* fn_1_39360(void* a, s32 i);
void* fn_1_80D60(void* a, s32 i);
void* fn_1_E4C4(void);
void fn_1_6B550(void* self, void* arg);
}

extern "C" void fn_1_6B418(void* self) {
    char* mgr = lbl_1_bss_B834;
    for (s32 i = 0; i < *(s32*)(mgr + 0xF0); i++) {
        fn_1_6B550(self, *(void**)fn_1_39360(mgr, i));
    }
}

extern "C" void fn_1_6B484(void* self) {
    char* game = lbl_1_bss_28B0;
    void* list = lbl_1_bss_1ED2C;
    s32 n = *(s32*)(game + 0x188);
    if (*(s32*)(game + 0x180) == 5) {
        n = *(s32*)(lbl_1_bss_27C0 + 0x5C);
    }
    for (s32 i = 0; i < n; i++) {
        fn_1_6B550(self, fn_1_80D60(list, i));
    }
}

extern "C" void fn_1_6B514(void* self) {
    void* racer = fn_1_E4C4();
    if (racer != 0) {
        fn_1_6B550(self, racer);
    }
}
