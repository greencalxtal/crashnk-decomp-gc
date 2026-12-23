// main_rel unit .text 0x2222D0-0x222444
#include "rel/vv_flare.h"

struct List {
    u8 pad0[8];
    void** data;    // 0x08
    s32 count;      // 0x0C
};
struct Meta {
    u8 pad0[0x28];
    List* list;     // 0x28
};

extern "C" {
extern Meta* lbl_1_bss_5F0A4[];
extern u8 lbl_1_bss_5F0A8[];
extern u32 lbl_1_bss_60ADC;
void fn_1_222464();
}

static inline s32 indexOf(List* l, void* v) {
    for (s32 i = 0; i < l->count; i++) {
        if (l->data[i] == v) return i;
    }
    return -1;
}

#pragma opt_propagation off
extern "C" void fn_1_2222D0() {
    Meta* m = lbl_1_bss_5F0A4[0];
    char* str = lbl_1_data_31EB0;
    s32 idx = META_COUNT(m);
    fn_800566BC(m, str + 0x300, 2);
    void* v = fn_80056688(m, str + 0x60);
    s32 at = indexOf(m->list, v);
    void* obj = fn_8005A4DC(v, 1);
    fn_80045A94(obj, 0x12C);
    U32_AT(obj, 0x1C) = (u32)lbl_1_bss_5F0A8;
    fn_800565F4(m, at, obj);
    u8* p = fn_80056674(m, idx);
    U32_AT(p, 0x38) = lazyHandle(&lbl_1_bss_60ADC);
    U32_AT(p, 0x40) = 4;
    p[0x26] = 0;
    p = fn_80056674(m, idx + 1);
    U32_AT(p, 0x34) = 4;
    p[0x26] = 0;
    fn_80056738(m, str + 0x324, str + 0x32C, str + 0x334, idx);
    fn_80056B24((void*)fn_1_222464);
}
