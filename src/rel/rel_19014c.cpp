// REL unit .text 0x19014C..0x190298: getMetaObject of a compound-field class (parent
// igCompoundMetaField_getMetaObject, 0x38-byte instances, create fn_1_190008, no init).
// Slot and once-flags in lbl_1_bss_49DC8. Same shape as fn_1_18F674 (rel_18f674.cpp).
#include "rel/twins.h"

struct RefHdr {
    u32 f0;
    u32 refs;  // 0x04
};

extern "C" {
extern u8 lbl_1_bss_49DC8[];
extern char lbl_1_data_20B5C[];
extern char lbl_1_data_20B64[];
void fn_80057240(void** result, u32 abstract, void* slot, void* parent, void* hook,
                 void* getMeta, char* name, u32 size, void* create, void* unused1,
                 void* init, void* unused2, void* fields);
void igCompoundMetaField_getMetaObject(void** out);
void fn_1_188B94();
void fn_1_190298();
void fn_1_190008();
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

extern "C" void fn_1_19014C(void** out) {
    u8* bss = lbl_1_bss_49DC8;
    void* v[2];
    initOnce(bss);
    fn_80057240(&v[0], 0, bss + 0x3CC, (void*)igCompoundMetaField_getMetaObject, (void*)fn_1_188B94,
                (void*)fn_1_190298, lbl_1_data_20B64, 0x38, (void*)fn_1_190008, 0, 0, 0,
                lbl_1_data_20B5C);
    metaReturn(v, out);
}
