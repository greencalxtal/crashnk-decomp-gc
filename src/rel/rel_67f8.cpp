// REL unit .text 0x67F8..0x6914 (inside auto/tu_0067f8): feeds the global
// timing object from self and stores the resulting stamp at +0x10; the
// 0x368/0x369 flags select the retail timing values and a refresh call.

extern "C" {
extern void* lbl_1_bss_84C0;
extern void* lbl_1_bss_48F78;
extern void* lbl_1_bss_28B0;
extern float lbl_1_rodata_160;
void fn_1_169924(void*, int);
void fn_1_169918(void*, float);
void fn_1_169540(void*, int, int);
int fn_1_1699E8(void*);
void fn_1_5114(char*);

void fn_1_67F8(char* self) {
    char* g = (char*)lbl_1_bss_84C0;
    int r31 = *(int*)(*(char**)(g + 0xC) + 0xC);
    int r30 = *(int*)(*(char**)(g + 4) + 0xC);
    if (*(unsigned char*)(self + 4) == 0)
        return;
    char* tm = (char*)lbl_1_bss_48F78;
    if (*(unsigned char*)(self + 0x368) != 0) {
        int mode = *(int*)((char*)lbl_1_bss_28B0 + 0x180);
        if (mode == 5) {
            fn_1_169924(tm, 0x3C);
            fn_1_169918(tm, lbl_1_rodata_160);
        } else {
            fn_1_169924(tm, *(int*)(self + 0x36C));
            fn_1_169918(tm, *(float*)(self + 0x370));
        }
        if (*(unsigned char*)(self + 0x369) != 0) {
            unsigned char want = (*(int*)((char*)lbl_1_bss_28B0 + 0x180) != 7);
            if (*(unsigned char*)(self + 0x39) != want) {
                *(unsigned char*)(self + 0x39) = want;
                fn_1_5114(self);
            }
        }
    }
    fn_1_169540(tm, r31, r30);
    *(int*)(self + 0x10) = fn_1_1699E8(tm);
}
}
