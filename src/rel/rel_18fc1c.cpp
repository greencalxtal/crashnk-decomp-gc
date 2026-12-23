// REL unit .text 0x18FC1C..0x18FCE8: field initialiser of a one-field class (the
// init of the class at lbl_1_bss_4A184). Binds the meta field to lbl_1_bss_4A18C.
#include "rel/twins.h"

struct RelGlob {
    u8 pad0[0x34];
    void* p34;
};

struct RelField {
    u8 pad0[0x34];
    u8 flag34;
    u8 pad35[3];
    void* p38;
};

extern "C" {
extern RelGlob* lbl_802329D0;
extern void* lbl_1_bss_4A184;
extern void* lbl_1_bss_4A18C;
extern char lbl_1_data_20160[];

s32 fn_80056B18(void* meta);
void* fn_80056674(void* meta, s32 index);
void fn_800566BC(void* meta, char* creators, s32 count);
void fn_80056738(void* meta, char* names, char* slots, char* offsets, s32 value);
void* fn_800575B0(void* arg);
}

static void bindField(void* meta, s32 index, void** global) {
    RelField* f = (RelField*)fn_80056674(meta, index);
    if (*global == 0)
        *global = fn_800575B0(lbl_802329D0->p34);
    f->p38 = *global;
    f->flag34 = 1;
}

extern "C" void fn_1_18FC1C() {
    void* meta = lbl_1_bss_4A184;
    char* base = lbl_1_data_20160;
    s32 index = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x9C8, 1);
    bindField(meta, index, &lbl_1_bss_4A18C);
    fn_80056738(meta, base + 0x9D8, base + 0x9DC, base + 0x9E0, index);
}
