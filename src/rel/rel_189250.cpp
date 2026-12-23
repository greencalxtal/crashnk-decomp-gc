// REL unit .text 0x189250..0x189364: finds the field of the class at lbl_1_bss_4A050 in its
// field table, makes the editable copy and registers it (fn_800565F4), retail fn_1_189250.
#include "rel/meta_reg.h"

extern "C" {
extern void* lbl_1_bss_4A050;
extern u8 lbl_1_bss_4A058[];
extern void* lbl_80233854;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, s32 count);
void* fn_80056688(void* meta, const char* name);
void* fn_8005A4DC(void* field, s32 flag);
void fn_8005DE90();
void fn_800565F4(void* meta, s32 index, void* field);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);

void fn_1_189250() {
    void* meta = lbl_1_bss_4A050;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(lbl_1_data_20160 + 0x384), 1);
    void* f = fn_80056688(meta, (const char*)(lbl_1_data_20160 + 0x24));
    u8* table = *(u8**)((u8*)meta + 0x28);
    s32 count = *(s32*)(table + 0xC);
    void** arr = *(void***)(table + 0x8);
    s32 idx = -1;
    for (s32 i = 0; i < count; i++) {
        if (arr[i] == f) {
            idx = i;
            break;
        }
    }
    u8* obj = (u8*)fn_8005A4DC(f, 1);
    if (lbl_80233854 == 0) fn_8005DE90();
    *(void**)(obj + 0x3C) = lbl_80233854;
    *(u32*)(obj + 0x38) = 0;
    *(void**)(obj + 0x1C) = lbl_1_bss_4A058;
    fn_800565F4(meta, idx, obj);
    fn_80056738(meta, lbl_1_data_20160 + 0x394, lbl_1_data_20160 + 0x398, lbl_1_data_20160 + 0x39C, (void*)n);
}
}
