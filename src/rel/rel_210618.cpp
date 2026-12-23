// REL unit .text 0x210618..0x210770: meta fields of igStreamingQueue.
#define VV_FIND_ONE_ARG
#include "rel/vv_volume.h"

extern "C" {
void fn_80045A94(void* f, int a);
void fn_80031D30(void* f, const char* name);
void fn_1_2102B8();
extern void* lbl_1_bss_5D414[];  // meta object
extern u32 lbl_1_bss_5D3F4;      // igStreamingSource meta object
}

static inline void* meta(void** p) { return *p; }
static inline SceneField* field(void* m, s32 idx) { return (SceneField*)fn_80056674(m, idx); }

#pragma opt_propagation off
extern "C" void fn_1_210618() {
    char* str = lbl_1_data_2F010;
    void* m = meta(lbl_1_bss_5D414);
    s32 base = fn_80056B18(m);
    SceneField* f;
    fn_800566BC(m, str + 0x460, 5);
    *(unsigned short*)((u8*)field(m, base) + 0x14) = 4;
    fn_80045A94(field(m, base + 1), -1);
    f = field(m, base + 2);
    fn_80031D30(f, str + 0x4CC);
    // fn_1_2102B8 returns u32; only its address is stored here.
    *(void (**)())((u8*)f + 0x34) = fn_1_2102B8;
    f = field(m, base + 3);
    f->f38 = sceneTexType(&lbl_1_bss_5D3F4);
    f = field(m, base + 4);
    f->f38 = sceneTexType(&lbl_1_bss_5D3F4);
    fn_80056738(m, str + 0x490, str + 0x4A4, str + 0x4B8, base);
}
