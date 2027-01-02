// REL unit .text 0x20FED0..0x20FFCC: meta fields of igStreamingSource.
#define VV_FIND_ONE_ARG
#include "rel/vv_volume.h"

extern "C" {
void fn_80069550(void* f, int a);
void fn_80045A94(void* f, int a);
void fn_80031D30(void* f, const char* name);
void fn_80056B24(void (*fn)());
void fn_1_20FC5C();
void fn_1_20FFCC();
void fn_1_210038();
extern void* lbl_1_bss_5D3F4[];  // meta object
}

static inline void* meta(void** p) { return *p; }
static inline SceneField* field(void* m, s32 idx) { return (SceneField*)fn_80056674(m, idx); }

#pragma opt_propagation off
extern "C" void fn_1_20FED0() {
    char* str = lbl_1_data_2F010;
    void* m = meta(lbl_1_bss_5D3F4);
    s32 base = fn_80056B18(m);
    fn_800566BC(m, str + 0x33C, 4);
    *(unsigned short*)((u8*)field(m, base) + 0x14) = 4;
    fn_80069550(field(m, base + 1), 0);
    fn_80045A94(field(m, base + 2), -1);
    SceneField* f = field(m, base + 3);
    fn_80031D30(f, str + 0x3A8);
    // fn_1_20FC5C returns u32; only its address is stored here.
    *(void (**)())((u8*)f + 0x34) = fn_1_20FC5C;
    fn_80056738(m, str + 0x378, str + 0x388, str + 0x398, base);
    void (*fp)() = fn_1_20FFCC;
    u8* cur = (u8*)meta(lbl_1_bss_5D3F4);
    *(void (**)())(cur + 0x3C) = fp;
    fn_80056B24(fn_1_210038);
}
