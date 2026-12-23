// REL unit .text 0x1E6394..0x1E696C: field setup of vvGc3rdBufferSystem.
#define VV_FIND_ONE_ARG // caller leaves r4 stale
#include "rel/vv_fire.h"

extern "C" {
extern u32 lbl_80239590;
extern u32 lbl_802395D0;
extern u32 lbl_802396C8;
extern u32 lbl_80239760;
extern u32 lbl_80239548;
extern u32 lbl_80239410;
extern u32 lbl_80239350;
extern u32 lbl_80239300;
extern u32 lbl_802393E0;
extern u32 lbl_80239380;
extern u32 lbl_80239390;
extern u32 lbl_802393A8;
extern u32 lbl_1_bss_566A4;
extern u32 lbl_1_bss_5668C;
extern FRt* lbl_1_bss_5664C;
extern FRt* lbl_1_bss_565DC;
extern char lbl_1_data_29C18[];
void fn_1_1E5778();
void fn_1_1E5B9C();
}

struct RefField {
    u8 pad0[0x26];
    u8 f26;
    u8 pad27[0x34 - 0x27];
    u8 f34;
    u8 pad35[0x38 - 0x35];
    u32 f38;
    u32 f3C;
    u32 f40;
};

struct MetaHooks {
    u8 pad0[0x3C];
    void (*f3C)();
    void (*f40)();
};

extern "C" void fn_1_1E6394() {
    FRt* m = lbl_1_bss_5664C;
    char* str = lbl_1_data_29C18;
    s32 base = fn_80056B18(m);
    fn_800566BC(m, str + 0x250, 0xF);
    RefField* f;

    f = (RefField*)fn_80056674(m, base);
    if (lbl_80239590 == 0) lbl_80239590 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_80239590;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 1);
    if (lbl_802395D0 == 0) lbl_802395D0 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_802395D0;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 2);
    if (lbl_802396C8 == 0) lbl_802396C8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_802396C8;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 3);
    if (lbl_80239760 == 0) lbl_80239760 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_80239760;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 4);
    if (lbl_80239548 == 0) lbl_80239548 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_80239548;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 5);
    if (lbl_80239410 == 0) lbl_80239410 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_80239410;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 6);
    if (lbl_80239350 == 0) lbl_80239350 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_80239350;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 7);
    if (lbl_80239300 == 0) lbl_80239300 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_80239300;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 8);
    if (lbl_802393E0 == 0) lbl_802393E0 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_802393E0;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 9);
    if (lbl_80239380 == 0) lbl_80239380 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_80239380;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 10);
    if (lbl_80239390 == 0) lbl_80239390 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_80239390;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 11);
    if (lbl_802393A8 == 0) lbl_802393A8 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_802393A8;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 12);
    if (lbl_1_bss_566A4 == 0) lbl_1_bss_566A4 = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_566A4;
    f->f40 = 4;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 13);
    if (lbl_1_bss_5668C == 0) lbl_1_bss_5668C = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_5668C;
    f->f34 = 1;
    f->f26 = 0;

    f = (RefField*)fn_80056674(m, base + 14);
    if (lbl_1_bss_5668C == 0) lbl_1_bss_5668C = fn_800575B0(lbl_802329D0->f34);
    f->f38 = lbl_1_bss_5668C;
    f->f34 = 1;
    f->f26 = 0;

    fn_80056738(m, str + 0x398, str + 0x3D4, str + 0x410, base);
    ((MetaHooks*)lbl_1_bss_5664C)->f40 = fn_1_1E5778;
    ((MetaHooks*)lbl_1_bss_565DC)->f3C = fn_1_1E5B9C;
}
