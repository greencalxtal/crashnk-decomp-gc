// REL unit .text 0x1DF384..0x1DF634: meta fields of vvAlphaController2.
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

extern "C" {
void fn_8003A1D4(void* f, float v);
void fn_80031D30(void* f, const char* name);
void fn_8001F2FC(void* f, int a);
void fn_80056B24(void (*fn)());
u32 fn_80054328(void* a, void* b, void* c, int n);
extern char lbl_1_data_28900[];
extern float lbl_1_rodata_17328[];
void fn_80048270(void* f, long long v);
void fn_80045A94(void* f, int a);
extern void* lbl_1_bss_55130[];
extern u32 lbl_1_bss_55164[];
extern u32 lbl_1_bss_55168[];
extern u32 lbl_1_bss_55174[];
extern u32 lbl_80239380[];
void fn_1_1DEE88();
void fn_1_1DF654();
}

static inline void* meta(void** p) { return *p; }
static inline SceneField* field(void* m, s32 idx) { return (SceneField*)fn_80056674(m, idx); }

#pragma opt_propagation off
extern "C" void fn_1_1DF384() {
    char* str = lbl_1_data_28900;
    void* m = meta(lbl_1_bss_55130);
    s32 base = fn_80056B18(m);
    SceneField* f;
    fn_800566BC(m, str + 0x23C, 12);
    fn_8003A1D4(field(m, base), lbl_1_rodata_17328[0]);
    f = field(m, base + 1);
    f->f38 = sceneTexType(lbl_1_bss_55164);
    f->f34 = 1;
    f = field(m, base + 2);
    f->f38 = sceneTexType(lbl_1_bss_55168);
    f->f34 = 1;
    f = field(m, base + 4);
    f->f38 = sceneTexType(lbl_1_bss_55174);
    f = field(m, base + 5);
    fn_80031D30(f, str + 0x378);
    // fn_1_1DEE88 returns u32; only its address is stored here.
    *(void (**)())((u8*)f + 0x34) = fn_1_1DEE88;
    f = field(m, base + 6);
    fn_8001F2FC(f, 1);
    f->f26 = 0;
    f = field(m, base + 7);
    fn_80048270(f, -1);
    f->f26 = 0;
    f = field(m, base + 8);
    fn_80045A94(f, -1);
    f->f26 = 0;
    f = field(m, base + 9);
    fn_80045A94(f, -1);
    f->f26 = 0;
    f = field(m, base + 10);
    f->f38 = sceneTexType(lbl_80239380);
    f->f34 = 1;
    f->f26 = 0;
    f = field(m, base + 11);
    fn_8001F2FC(f, 1);
    f->f26 = 0;
    fn_80056738(m, str + 0x2E8, str + 0x318, str + 0x348, base);
    fn_80056B24(fn_1_1DF654);
}
