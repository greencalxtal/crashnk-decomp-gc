// REL unit .text 0x2416E0..0x2417DC: recover helper. Calls
// slot 0x8 of lbl_1_bss_6647C with arg1, searches for arg3
// through fn_1_252930/fn_1_255D38, reports via fn_1_23939C/
// fn_1_23960C, and calls slot 0x8 again on success.

typedef unsigned int u32;
typedef signed int s32;

extern void* lbl_1_bss_6647C[];
extern char lbl_1_rodata_17DC8[];
extern char lbl_1_rodata_17DF8[];

extern "C" {
void fn_1_2416E0(void* arg0, void* arg1, void* arg2, void* arg3);
void fn_1_252930(void* out, void* str, int n);
s32 fn_1_255D38(void* a, void* b);
void fn_1_2528AC(void* str, int n);
void fn_1_23939C(void* dst, void* fmt, ...);
void fn_1_23960C(void* msg);
}

extern "C" void fn_1_2416E0(void* arg0, void* arg1, void* arg2, void* arg3) {
    (void)arg0;
    if (lbl_1_bss_6647C[0] != 0) {
        void* obj = lbl_1_bss_6647C[0];
        ((void (**)(void*, void*))*(void**)obj)[8 / 4](obj, arg1);
    }
    u32 sp8[3];
    fn_1_252930(sp8, arg3, 1);
    s32 temp = fn_1_255D38(arg2, sp8);
    fn_1_2528AC(sp8, -1);
    char msgBuf[0xD0];
    if (temp == -1) {
        fn_1_23939C(msgBuf, lbl_1_rodata_17DC8, arg3);
        fn_1_23960C(msgBuf);
        return;
    }
    fn_1_23939C(msgBuf, lbl_1_rodata_17DF8, (void*)temp);
    if (lbl_1_bss_6647C[0] != 0) {
        void* obj = lbl_1_bss_6647C[0];
        ((void (**)(void*, void*))*(void**)obj)[8 / 4](obj, arg1);
    }
}
