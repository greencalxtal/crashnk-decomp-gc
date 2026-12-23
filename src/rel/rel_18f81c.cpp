// REL unit .text 0x18F81C..0x18F990: field initialiser of the 0x14-byte class (the
// init function of fn_1_18F674). Binds three meta fields to the globals
// lbl_80233B00, lbl_80239990, lbl_802399C8 and sets the field table entries.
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
extern void* lbl_1_bss_4A170;
extern void* lbl_80233B00;
extern void* lbl_80239990;
extern void* lbl_802399C8;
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

extern "C" void fn_1_18F81C() {
    void* meta = lbl_1_bss_4A170;
    char* base = lbl_1_data_20160;
    s32 index = fn_80056B18(meta);
    fn_800566BC(meta, base + 0x974, 3);
    bindField(meta, index, &lbl_80233B00);
    bindField(meta, index + 1, &lbl_80239990);
    bindField(meta, index + 2, &lbl_802399C8);
    fn_80056738(meta, base + 0x988, base + 0x994, base + 0x9A0, index);
}
