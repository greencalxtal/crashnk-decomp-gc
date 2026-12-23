// REL unit .text 0x1EB030..0x1EB554: split aware renderer field setup, and the
// create-read-delete helper of the SceneInfoManager (0x18 bytes).
#include "rel/vv_scene.h"

extern "C" {
extern void* lbl_1_bss_58EE4;
extern u32 lbl_80240390;
extern u32 lbl_1_bss_58E94;
extern u32 lbl_80239270;
extern u32 lbl_80239280;
extern u32 lbl_80233D00;
extern u32 lbl_1_bss_565DC;
extern const float lbl_1_rodata_173D0;
extern char lbl_1_data_240CC[];
extern char lbl_1_data_2B288[];
void fn_8001F2FC(void* field, int value);
void fn_8003A1D4(void* field, float value);
}

struct ManagerBase : SceneBase {
    ManagerBase() { vt = (void**)lbl_1_data_240CC; }
    ~ManagerBase() { vt = (void**)lbl_1_data_240CC; }
};

struct RefZ {
    Rt* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    RefZ() { p = 0; }
    ~RefZ() {
        Rt* o = p;
        if (o) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

struct SceneInfoManagerObj : ManagerBase {
    u32 padC;
    RefZ r10, r14;
    SceneInfoManagerObj() { vt = (void**)lbl_1_data_2B288; }
    ~SceneInfoManagerObj() { vt = (void**)lbl_1_data_2B288; }
};

#pragma opt_propagation off
extern "C" void fn_1_1EB030() {
    void* meta = lbl_1_bss_58EE4;
    char* d = lbl_1_data_2A5F0;
    s32 base = fn_80056B18(meta, d);
    fn_800566BC(meta, d + 0x334, 13);
    SceneField* f;
    f = (SceneField*)fn_80056674(meta, base);
    f->f38 = sceneTexType(&lbl_80240390);
    f->f34 = 1;
    f->f26 = 0;
    f = (SceneField*)fn_80056674(meta, base + 1);
    fn_8001F2FC(f, 1);
    f->f26 = 0;
    f = (SceneField*)fn_80056674(meta, base + 2);
    f->f38 = sceneTexType(&lbl_1_bss_58E94);
    f = (SceneField*)fn_80056674(meta, base + 3);
    f->f38 = sceneTexType(&lbl_80240A60);
    f->f40 = 4;
    f = (SceneField*)fn_80056674(meta, base + 4);
    f->f38 = sceneTexType(&lbl_80239430);
    f->f40 = 4;
    f->f26 = 0;
    f = (SceneField*)fn_80056674(meta, base + 5);
    f->f38 = sceneTexType(&lbl_80239270);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(meta, base + 6);
    f->f38 = sceneTexType(&lbl_80239280);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(meta, base + 7);
    f->f38 = sceneTexType(&lbl_80233D00);
    f->f34 = 1;
    f->f26 = 0;
    f = (SceneField*)fn_80056674(meta, base + 8);
    f->f38 = sceneTexType(&lbl_80233D00);
    f->f34 = 1;
    f->f26 = 0;
    fn_8003A1D4(fn_80056674(meta, base + 10), lbl_1_rodata_173D0);
    fn_8003A1D4(fn_80056674(meta, base + 11), lbl_1_rodata_173D0);
    f = (SceneField*)fn_80056674(meta, base + 12);
    f->f38 = sceneTexType(&lbl_1_bss_565DC);
    f->f26 = 0;
    fn_80056738(meta, d + 0x444, d + 0x478,
                d + 0x4AC, base);
}

extern "C" u32 fn_1_1EB3F4() {
    SceneInfoManagerObj* obj = new SceneInfoManagerObj;
    u32 value = *(u32*)((u8*)obj + lbl_802329D0->off);
    delete obj;
    return value;
}
