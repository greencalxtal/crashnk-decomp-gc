// REL unit .text 0x17D908..0x17DA54: vvInstancedActorList_getMetaObject.
// Makes sure the two once-flags at lbl_1_bss_492A8 +0x435/+0x436 are set, then
// fetches the class reference of the list class through fn_80057240 (parent
// igObjectList_getMetaObject, instance size 0x14, default fn_1_17D848) into a
// temporary, stores it at *self and swaps the counts (+4) of the old and new
// references.

#include "rel/twins.h"

extern "C" {
void fn_80057240(void* out, u8 abstractFlag, void** slot, void* parentGet, void* parentClass,
                 void* ownClass, const char* name, u32 size, void* defaultValue, u32 unused,
                 void* fieldInit, void* unused2, void* fields);
void fn_800590E4(void* p);
void igObjectList_getMetaObject();
void fn_1_17B238();
void fn_1_17DA54();
void fn_1_17D848();
extern char lbl_1_bss_492A8;
extern char lbl_1_data_1E93C;
extern char lbl_1_data_1E944;
}

// Counted reference, count at +4.
static inline void ref_inc(void* p) {
    if (p) ((u32*)p)[1]++;
}

static inline void ref_dec(void* p) {
    if (p) {
        u32 n = ((u32*)p)[1] - 1;
        ((u32*)p)[1] = n;
        if ((n & 0x7FFFFF) == 0) fn_800590E4(p);
    }
}

extern "C" void vvInstancedActorList_getMetaObject(void** self) {
    u8* b = (u8*)&lbl_1_bss_492A8;
    if (b[0x436] == 0) {
        b[0x435] = 0;
        b[0x436] = 1;
    }
    if (b[0x435] == 0) b[0x435] = 1;

    void* tmp = 0;
    fn_80057240(&tmp, 0, (void**)(b + 0x4B0), (void*)&igObjectList_getMetaObject,
                (void*)&fn_1_17B238, (void*)&fn_1_17DA54, &lbl_1_data_1E944, 0x14,
                (void*)&fn_1_17D848, 0, 0, 0, &lbl_1_data_1E93C);
    ref_inc(tmp);
    void* saved = tmp;
    ref_dec(tmp);
    *self = saved;
    ref_inc(*self);
    ref_dec(saved);
}
