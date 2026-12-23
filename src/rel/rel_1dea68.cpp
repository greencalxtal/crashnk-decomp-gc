// REL unit .text 0x1DEA68..0x1DEBE8: meta fields of vvAlphaController.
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
extern void* lbl_1_bss_55104[];
extern u32 lbl_1_bss_55120[];
extern u32 lbl_1_bss_55174[];
void fn_1_1DE614();
void fn_1_1DEC08();
}

static inline void* meta(void** p) { return *p; }
static inline SceneField* field(void* m, s32 idx) { return (SceneField*)fn_80056674(m, idx); }

#pragma opt_propagation off
extern "C" void fn_1_1DEA68() {
    char* str = lbl_1_data_28900;
    void* m = meta(lbl_1_bss_55104);
    s32 base = fn_80056B18(m);
    SceneField* f;
    fn_800566BC(m, str + 0xDC, 6);
    fn_8003A1D4(field(m, base), lbl_1_rodata_17328[0]);
    f = field(m, base + 1);
    f->f38 = sceneTexType(lbl_1_bss_55120);
    f->f34 = 1;
    f = field(m, base + 3);
    f->f38 = sceneTexType(lbl_1_bss_55174);
    f = field(m, base + 4);
    fn_80031D30(f, str + 0x19C);
    *(void (**)())((u8*)f + 0x34) = fn_1_1DE614;
    f = field(m, base + 5);
    fn_8001F2FC(f, 1);
    f->f26 = 0;
    fn_80056738(m, str + 0x154, str + 0x16C, str + 0x184, base);
    fn_80056B24(fn_1_1DEC08);
}
