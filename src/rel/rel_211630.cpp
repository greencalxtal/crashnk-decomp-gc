// REL unit .text 0x211630..0x21187C: igAudio2Context meta field registration.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_volume.h"

extern "C" {
void fn_1_21187C();
extern u32 lbl_80239920;
extern u32 lbl_80233500;
}

static inline void* meta(void** p) { return *p; }

struct MetaTail {
    u8 pad0[0x3C];
    void (*f3C)();
};

#pragma opt_propagation off
extern "C" void fn_1_211630() {
    char* str = lbl_1_data_2F010;
    Pool5D288* pool = &lbl_1_bss_5D288;
    void* m = meta((void**)&pool->audioContextMeta);
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xA70, 8);
    u8* first = fn_80056674(m, idx);
    *(unsigned short*)(first + 0x14) = 4;
    SceneField* f = (SceneField*)fn_80056674(m, idx + 1);
    f->f38 = sceneTexType(&lbl_80239920);
    f = (SceneField*)fn_80056674(m, idx + 2);
    f->f38 = sceneTexType(&pool->listenerMeta);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(m, idx + 3);
    f->f38 = sceneTexType(&pool->volumeGroup);
    f = (SceneField*)fn_80056674(m, idx + 4);
    f->f38 = sceneTexType(&pool->voiceGroupList);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(m, idx + 5);
    f->f38 = sceneTexType(&pool->streamingQueueList);
    f->f34 = 1;
    f = (SceneField*)fn_80056674(m, idx + 6);
    f->f38 = lbl_80233500;
    f = (SceneField*)fn_80056674(m, idx + 7);
    f->f38 = sceneTexType(&pool->sourceList);
    f->f34 = 1;
    fn_80056738(m, str + 0xAF0, str + 0xB10, str + 0xB30, idx);
    ((MetaTail*)pool->audioContextMeta)->f3C = fn_1_21187C;
}
