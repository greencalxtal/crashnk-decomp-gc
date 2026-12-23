// REL unit .text 0x1DB08C..0x1DB148 (VV rendering: meta fields).
typedef long long s64;
typedef signed long s32;

extern "C" {
extern void* lbl_1_bss_53BAC;
extern char lbl_1_data_281E8[];
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 idx);
void fn_80048270(void* field, s64 value);
void fn_80045A94(void* field, s32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);

void fn_1_1DB08C() {
    void* m = lbl_1_bss_53BAC;
    char* str = lbl_1_data_281E8;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x44, 6);
    fn_80048270(fn_80056674(m, idx), -1);
    fn_80048270(fn_80056674(m, idx + 1), -1);
    fn_80045A94(fn_80056674(m, idx + 4), -1);
    fn_80056738(m, str + 0xAC, str + 0xC4, str + 0xDC, idx);
}
}
