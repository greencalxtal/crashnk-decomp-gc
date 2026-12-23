// REL unit .text 0x17DE9C..0x17DFF8: vvInstancedActor_getMetaObject.
// Same shape as vvInstancedActorList_getMetaObject (rel_17d908): once-flags at
// lbl_1_bss_492A8 +0x435/+0x436, fn_80057240 with the class slot at +0x4B8
// (parent igNode_getMetaObject, instance size 0x180, default fn_1_17DB44,
// field init fn_1_17DFF8, callback fn_1_17E2C8), then the reference swap.

#include "rel/twins.h"

extern "C" {
void fn_80057240(void* out, u8 abstractFlag, void** slot, void* parentGet, void* parentClass,
                 void* ownClass, const char* name, u32 size, void* defaultValue, u32 unused,
                 void* fieldInit, void* unused2, void* fields);
void fn_800590E4(void* p);
void igNode_getMetaObject();
void fn_1_17B5B0();
void fn_1_10430();
void fn_1_17DB44();
void fn_1_17DFF8();
void fn_1_17E2C8();
extern char lbl_1_bss_492A8;
extern char lbl_1_data_1E9B4;
extern char lbl_1_data_1E9C8;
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

extern "C" void vvInstancedActor_getMetaObject(void** self) {
    u8* b = (u8*)&lbl_1_bss_492A8;
    if (b[0x436] == 0) {
        b[0x435] = 0;
        b[0x436] = 1;
    }
    if (b[0x435] == 0) b[0x435] = 1;

    void* tmp = 0;
    fn_80057240(&tmp, 0, (void**)(b + 0x4B8), (void*)&igNode_getMetaObject,
                (void*)&fn_1_17B5B0, (void*)&fn_1_10430, &lbl_1_data_1E9C8, 0x180,
                (void*)&fn_1_17DB44, 0, (void*)&fn_1_17DFF8, (void*)&fn_1_17E2C8,
                &lbl_1_data_1E9B4);
    ref_inc(tmp);
    void* saved = tmp;
    ref_dec(tmp);
    *self = saved;
    ref_inc(*self);
    ref_dec(saved);
}
