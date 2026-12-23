// REL unit .text 0x22B450..0x22B4E0: fn_1_X0022B450. Queries the registered
// object at lbl_6092C (index from fn_80056B18), sets its name and count from
// lbl_1_data_33008, scales a float (lbl_1_rodata_179F0) and forwards the three
// float-pair slots to fn_80056738.
#include "rel/twins.h"

extern "C" {
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, s32 count);
void* fn_80056674(void* meta, s32 index);
void fn_8003A1D4(void* f, float v);
void fn_80056738(void* object, void* a, void* b, void* c, void* value);
extern void* lbl_1_bss_6092C;
extern char lbl_1_data_33008[];
extern const float lbl_1_rodata_179F0;
}

extern "C" void fn_1_X0022B450() {
    void* obj = lbl_1_bss_6092C;
    char* d = lbl_1_data_33008;
    s32 idx = fn_80056B18(obj);
    fn_800566BC(obj, d + 0x14, 2);
    void* p = fn_80056674(obj, idx);
    fn_8003A1D4(p, lbl_1_rodata_179F0);
    fn_80056738(obj, d + 0x3C, d + 0x44, d + 0x4C, (void*)(u32)idx);
}
