// REL unit .text 0x1EBBB0..0x1EBDE8: fn_1_1EBBB0, meta field registration of vvSceneInfo,
// and fn_1_1EBC70, create-read-delete of a 0x20-byte renderer object:
// allocates it, reads the word at the context's +0x390 offset, deletes it and
// returns the word.
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58F28;
extern char lbl_1_data_247B0[];
extern char lbl_1_data_2B448[];
}

static inline void* loadSlot(void** slot) { return *slot; }

#pragma opt_propagation off
extern "C" void fn_1_1EBBB0() {
    void* m = loadSlot(&lbl_1_bss_58F28);
    char* str = lbl_1_data_2A5F0;
    s32 idx = ((s32 (*)(void*))fn_80056B18)(m);
    fn_800566BC(m, str + 0x550, 2);
    SceneField* f = (SceneField*)fn_80056674(m, idx + 1);
    f->f38 = sceneTexType(&lbl_80240A60);
    fn_80056738(m, str + 0x580, str + 0x588, str + 0x590, idx);
}
#pragma opt_propagation reset

struct RenderBase : ObjBase {
    RefT r8;
    RenderBase() {
        vt = (void**)lbl_1_data_247B0;
        r8.p = 0;
    }
    ~RenderBase() { vt = (void**)lbl_1_data_247B0; }
};

struct RendererObj : RenderBase {
    RefT rC, r10, r14;
    u8 pad18[8];
    RendererObj() {
        vt = (void**)lbl_1_data_2B448;
        rC.p = 0;
        r10.p = 0;
        r14.p = 0;
    }
    ~RendererObj() { vt = (void**)lbl_1_data_2B448; }
};

extern "C" u32 fn_1_1EBC70() {
    RendererObj* obj = new RendererObj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
