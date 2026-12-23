// REL unit .text 0x18FD90..0x18FEDC: getMetaObject of a data-list class (parent
// igDataList_getMetaObject, create fn_1_18FCE8, init fn_1_18FF30, no field table).
// Slot and once-flags in lbl_1_bss_49DC8. Same shape as fn_1_18F674 (rel_18f674.cpp).
#include "rel/twins.h"

struct RefHdr {
    u32 f0;
    u32 refs;  // 0x04
};

extern "C" {
extern u8 lbl_1_bss_49DC8[];
extern char lbl_1_data_20B44[];
void fn_80057240(void** result, u32 abstract, void* slot, void* parent, void* hook,
                 void* getMeta, char* name, u32 size, void* create, void* unused1,
                 void* init, void* unused2, void* fields);
void igDataList_getMetaObject(void** out);
void fn_1_1887C8();
void fn_1_18FEDC();
void fn_1_18FCE8();
void fn_1_18FF30();
void fn_800590E4(void* p);
}

static void initOnce(u8* b) {
    if (b[0x1EA] == 0) {
        b[0x1E9] = 0;
        b[0x1EA] = 1;
    }
    if (b[0x1E9] == 0)
        b[0x1E9] = 1;
}

static void refAdd(void* p) {
    if (p)
        ((RefHdr*)p)->refs += 1;
}

static void refRelease(void* p) {
    if (p) {
        RefHdr* h = (RefHdr*)p;
        h->refs = h->refs - 1;
        if ((h->refs & 0x7FFFFF) == 0)
            fn_800590E4(p);
    }
}

// IG_META_RETURN: v[1] = v[0], addRef, release v[0], *out = v[1], addRef, release v[1].
static void metaReturn(void** v, void** out) {
    v[1] = v[0];
    refAdd(v[1]);
    refRelease(v[0]);
    *out = v[1];
    refAdd(*out);
    refRelease(v[1]);
}

extern "C" void fn_1_18FD90(void** out) {
    u8* bss = lbl_1_bss_49DC8;
    void* v[2];
    initOnce(bss);
    fn_80057240(&v[0], 0, bss + 0x3C4, (void*)igDataList_getMetaObject, (void*)fn_1_1887C8,
                (void*)fn_1_18FEDC, lbl_1_data_20B44, 0x14, (void*)fn_1_18FCE8, 0,
                (void*)fn_1_18FF30, 0, 0);
    metaReturn(v, out);
}
