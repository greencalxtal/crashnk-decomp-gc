// ig unit (fn_801300C8): field setup of one class.
#include "global.h"

extern "C" {
extern void* lbl_80242120;
extern char lbl_8021CFF8[];
extern const f32 lbl_801E7E90;
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void* fn_80056674(void* meta, s32 index);
void fn_8003A1D4(void* field, f32 value);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);

void fn_801300C8() {
    void* meta = lbl_80242120;
    char* const base = lbl_8021CFF8;
    s32 n = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x14, 2);
    fn_8003A1D4(fn_80056674(meta, n), lbl_801E7E90);
    fn_80056738(meta, base + 0x34, base + 0x3C, base + 0x44, n);
}
}
