// main_rel unit .text 0x218AB8-0x218B8C
// Meta fields of vvSortNode: m_otOffset, m_fOffset, m_iSorterMode, m_ptPackage.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_sortable.h"

extern "C" {
void fn_80031D30(void* field, const char* name);
void fn_80045A94(void* field, int v);
void* fn_1_21863C();
void* fn_1_218698();
extern void* lbl_1_bss_5D8F8[];
}

struct EnumField {
    u8 pad00[0x34];
    void* (*getMetaEnum)();  // 0x34
};

static inline void* meta(void** p) { return *p; }

#pragma opt_propagation off
extern "C" void fn_1_218AB8() {
    char* str = lbl_1_data_30AB8;
    void* m = meta(lbl_1_bss_5D8F8);
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xC4, 4);
    EnumField* f = (EnumField*)fn_80056674(m, idx);
    fn_80031D30(f, str + 0x138);
    f->getMetaEnum = fn_1_218698;
    fn_80045A94(fn_80056674(m, idx + 2), 4);
    f = (EnumField*)fn_80056674(m, idx + 3);
    fn_80031D30(f, str + 0x13C);
    f->getMetaEnum = fn_1_21863C;
    fn_80056738(m, str + 0x108, str + 0x118, str + 0x128, idx);
}
