// REL unit .text 0x1DFF48..0x1E009C: vvAlphaInterpolator meta getter. Equivalent, not matched.

typedef unsigned long u32;
typedef signed char s8;

#define RC_RETAIN(p) do { void* _p = (p); if (_p) *(u32*)((char*)_p + 4) += 1; } while (0)
#define RC_RELEASE(p) do { void* _p = (p); if (_p) { \
    u32 _n = *(u32*)((char*)_p + 4) - 1; *(u32*)((char*)_p + 4) = _n; \
    if ((_n & 0x1FF) == 0) fn_800590E4(_p); } } while (0)

extern "C" {
void fn_80057240(...);
void fn_800590E4(void* p);
void fn_1_1DFE30(void);
void fn_1_1E00F0(void);
void fn_1_1E009C(void);
void fn_80058D54(void);
void fn_1_17D784(void);
extern char lbl_1_bss_54E00[];
extern char lbl_1_data_28CF8[];
extern char lbl_1_data_28D00[];
}

extern "C" void vvAlphaInterpolator_getMetaObject(void** out) {
    char* g = lbl_1_bss_54E00;
    if (*(s8*)(g + 0x2EA) == 0) {
        g[0x2E9] = 0;
        g[0x2EA] = 1;
    }
    if (g[0x2E9] == 0) g[0x2E9] = 1;

    // Reg args r3..r10, then the five stack words the callee reads (retail layout).
    void* res = 0;
    fn_80057240(&res, 0, g + 0x374, (void*)fn_80058D54, (void*)fn_1_17D784,
                (void*)fn_1_1E009C, lbl_1_data_28D00, 0x20,
                (void*)fn_1_1DFE30, 0, (void*)fn_1_1E00F0, 0, lbl_1_data_28CF8);
    void* tmp = res;
    RC_RETAIN(tmp);
    RC_RELEASE(res);
    *out = tmp;
    RC_RETAIN(*out);
    RC_RELEASE(tmp);
}
