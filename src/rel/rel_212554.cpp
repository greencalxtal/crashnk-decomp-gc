// main_rel unit .text 0x212554-0x2126A0
// Names are placeholders: only offsets, symbols and callees are verified from retail.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_volume.h"

extern "C" u32 lbl_1_bss_5D510;
extern "C" u32 lbl_1_bss_5D4EC;

extern "C" {
extern char lbl_1_data_30770[];
extern char lbl_1_data_30948[];
void fn_800A66FC(void* m);
}

struct ListenerA : ObjBase {
    u32 f8;
    u8 mC[0x64 - 0xC];
    ListenerA() {
        vt = (void**)lbl_1_data_30770;
        f8 = 0;
        fn_800A66FC(mC);
    }
};

struct ListenerB : ListenerA {
    u8 m64[0x314 - 0x64];
    ListenerB() {
        vt = (void**)lbl_1_data_30948;
        fn_800A66FC(m64);
    }
};

#pragma opt_propagation off
extern "C" void fn_1_212554() {
    u32& slot = lbl_1_bss_5D510;
    u32 current = slot;
    void* m = (void*)current;
    char* str = lbl_1_data_2F010;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xD14, 3);
    SceneField* f = (SceneField*)fn_80056674(m, idx + 2);
    f->f38 = sceneTexType(&lbl_1_bss_5D4EC);
    fn_80056738(m, str + 0xD44, str + 0xD50, str + 0xD5C, idx);
}
#pragma opt_propagation reset
extern "C" s32 fn_1_212614() {
    ListenerB* p = new ListenerB;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
