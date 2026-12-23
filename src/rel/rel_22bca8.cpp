// REL unit .text 0x22BCA8..0x22BFC0: meta fields of vvILightStateSet and the
// instantiate helper of the 0x28-byte light state set.
// fn_80056B18 takes the meta object alone (retail leaves a stale high half in r4).
#define VV_FIND_ONE_ARG
#include "rel/vv_light_set.h"

struct PtrList {
    u8 pad0[8];
    s32* data;    // 0x08
    s32 count;    // 0x0C
};
struct MetaList {
    u8 pad0[0x28];
    PtrList* list;    // 0x28
};
struct FieldRef {
    u8 pad0[0x1C];
    void* f1C;
};

static inline s32 indexOf(PtrList* l, s32 item) {
    for (s32 i = 0; i < l->count; i++) {
        if (l->data[i] == item) return i;
    }
    return -1;
}

extern "C" {
s32 fn_80056688(void* meta, const char* name);
FieldRef* fn_8005A4DC(s32 item, int n);
void fn_80069550(void* f, const char* name);
void fn_800565F4(void* meta, s32 i, void* f);
void fn_80045A94(void* f, int a);
extern MetaList* lbl_1_bss_60948[];
extern char lbl_1_bss_6094C[];
extern char lbl_1_data_33008[];
extern void* lbl_1_data_33378[];
}

static inline MetaList* loadMeta(MetaList** p) { return *p; }

#pragma opt_propagation off
extern "C" void fn_1_X0022BCA8() {
    MetaList* m = loadMeta(lbl_1_bss_60948);
    char* str = lbl_1_data_33008;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xA4, 1);
    s32 item = fn_80056688(m, str + 0xC4);
    PtrList* l = m->list;
    s32 found = indexOf(m->list, item);
    FieldRef* f = fn_8005A4DC(item, 1);
    fn_80069550(f, str + 0xD4);
    f->f1C = lbl_1_bss_6094C;
    fn_800565F4(m, found, f);
    fn_80045A94(fn_80056674(m, idx), 2);
    fn_80056738(m, str + 0xB8, str + 0xBC, str + 0xC0, idx);
}
#pragma opt_propagation reset

struct LightSetB : SetGroup {
    u32 pad24;
    LightSetB() { vt = lbl_1_data_33378; }
    ~LightSetB() { vt = lbl_1_data_33378; }
};

extern "C" s32 fn_1_22BDB0() {
    LightSetB* p = new LightSetB;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
