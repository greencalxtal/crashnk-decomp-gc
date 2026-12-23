// REL unit .text 0x18F674..0x18F7C8: getMetaObject of the class whose instances are
// 0x14 bytes (create fn_1_18F528, field init fn_1_18F81C). The class slot and the
// two once-only flags live in lbl_1_bss_49DC8. Equivalent: the flag bytes are
// written through the same offsets, the meta return is the house IG_META_RETURN.
#include "rel/twins.h"

struct RefHdr {
    u32 f0;
    u32 refs;  // 0x04
};

extern "C" {
extern u8 lbl_1_bss_49DC8[];
extern char lbl_1_data_20AB0[];
extern char lbl_1_data_20AC0[];
void fn_80057240(void** result, u32 abstract, void* slot, void* parent, void* hook,
                 void* getMeta, char* name, u32 size, void* create, void* unused1,
                 void* init, void* unused2, void* fields);
void fn_80058D54();
void fn_1_17D784();
void fn_1_18F7C8();
void* fn_1_18F528();
void fn_1_18F81C();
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

extern "C" void fn_1_18F674(void** out) {
    u8* bss = lbl_1_bss_49DC8;
    void* v[2];
    initOnce(bss);
    fn_80057240(&v[0], 0, bss + 0x3A8, (void*)fn_80058D54, (void*)fn_1_17D784,
                (void*)fn_1_18F7C8, lbl_1_data_20AC0, 0x14, (void*)fn_1_18F528, 0,
                (void*)fn_1_18F81C, 0, lbl_1_data_20AB0);
    metaReturn(v, out);
}
