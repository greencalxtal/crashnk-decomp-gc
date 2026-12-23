// REL unit .text 0x1EBFB8..0x1EC21C: fn_1_1EBFB8, meta field registration of vvRenderer,
// and fn_1_1EC128, create-read-delete of a 0x18-byte object:
// allocates it, reads the word at the context's +0x390 offset, deletes it and
// returns the word.
#include "rel/vv_scene.h"

extern "C" void* lbl_1_bss_58F34;

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1EBFB8() {
    void* m = loadSlot(&lbl_1_bss_58F34);
    char* str = lbl_1_data_2A5F0;
    s32 idx = ((s32 (*)(void*))fn_80056B18)(m);
    fn_800566BC(m, str + 0x5B4, 5);
    SceneField* f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_8023F728);
    f->f34 = 1;
    f->f26 = 0;
    f = (SceneField*)fn_80056674(m, idx + 1);
    f->f38 = sceneTexType(&lbl_80240A60);
    f = (SceneField*)fn_80056674(m, idx + 2);
    f->f38 = sceneTexType(&lbl_80239430);
    f->f26 = 0;
    fn_80056738(m, str + 0x5FC, str + 0x610, str + 0x624, idx);
}
#pragma opt_propagation reset

extern "C" u32 fn_1_1EC128() {
    SceneObj* obj = new SceneObj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
