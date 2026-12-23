// main_rel unit .text 0x21863C-0x2186F4
// Lazily built enum meta objects of vvSortNode: PACKAGE_TYPE (4 values) and
// OFFSET_TYPE (2 values). Each takes the type name, value names and values.
#include "rel/vv_sortable.h"

extern "C" {
void* fn_80054328(void* name, void* names, void* values, s32 count);
extern void* lbl_1_bss_5D8F0;
extern void* lbl_1_bss_5D8F4;
}

extern "C" void* fn_1_21863C() {
    char* str = lbl_1_data_30AB8;
    if (!lbl_1_bss_5D8F0) lbl_1_bss_5D8F0 = fn_80054328(str + 0x6C, str + 0x4C, str + 0x5C, 4);
    return lbl_1_bss_5D8F0;
}

extern "C" void* fn_1_218698() {
    char* str = lbl_1_data_30AB8;
    if (!lbl_1_bss_5D8F4) lbl_1_bss_5D8F4 = fn_80054328(str + 0xAC, str + 0x9C, str + 0xA4, 2);
    return lbl_1_bss_5D8F4;
}
