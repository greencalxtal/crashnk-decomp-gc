// main_rel unit .text 0x4C128-0x4C28C
#include "global.h"

struct Binding {
    const char* key;
    const char* name;
};

extern "C" {
extern Binding lbl_1_rodata_143E8[];
extern char lbl_1_data_A3C8[];
extern void* lbl_1_bss_1ED2C;
void* fn_1_800DC(void* table, const char* name);
void fn_1_4BC60(const char* key, void* value);
void* fn_1_4B37C(char* a, s32 b);
s32 fn_1_AE5EC(void* a);
void fn_1_13A2DC(char* buf, s32 n, const char* fmt, ...);

s32 fn_1_4C128(void) {
    char buf[0x50];
    char* base = lbl_1_data_A3C8;
    for (Binding* b = lbl_1_rodata_143E8; b->key != 0; b++) {
        fn_1_4BC60(b->key, fn_1_800DC(lbl_1_bss_1ED2C, b->name));
    }
    void* obj = fn_1_4B37C(base + 0x5A8, 0);

    fn_1_13A2DC(buf, sizeof(buf), base + 0x5B0, fn_1_AE5EC(obj));
    fn_1_4BC60(base + 0x5C0, fn_1_800DC(lbl_1_bss_1ED2C, buf));

    fn_1_13A2DC(buf, sizeof(buf), base + 0x5D4, fn_1_AE5EC(obj));
    fn_1_4BC60(base + 0x5E4, fn_1_800DC(lbl_1_bss_1ED2C, buf));
    fn_1_4BC60(base + 0x5F4, fn_1_800DC(lbl_1_bss_1ED2C, buf));

    fn_1_13A2DC(buf, sizeof(buf), base + 0x600, fn_1_AE5EC(obj));
    fn_1_4BC60(base + 0x614, fn_1_800DC(lbl_1_bss_1ED2C, buf));
    return 1;
}
}
