// REL unit .text 0x1E57CC..0x1E5B9C: field registration of the
// vv3rdBufferSystem meta object (15 fields from the first free index).
#define VV_FIND_ONE_ARG
#include "rel/vv_scene.h"

extern "C" {
void fn_8001F2FC(void* field, int flag);
void fn_1_1E5B9C();
extern void* lbl_1_bss_565DC;
extern char lbl_1_data_29C18[];
extern u32 lbl_802408A8;
extern u32 lbl_80239490;
extern u32 lbl_8023ADA8;
extern u32 lbl_80239358;
extern u32 lbl_80239598;
extern u32 lbl_80240A88;
extern u32 lbl_8023ECA0;
}

static inline SceneField* field(void* meta, s32 idx) { return (SceneField*)fn_80056674(meta, idx); }

static inline void typedField(SceneField* f, u32* type) {
    f->f38 = sceneTexType(type);
    f->f34 = 1;
    f->f26 = 0;
}

static inline void typedField4(SceneField* f, u32* type) {
    f->f38 = sceneTexType(type);
    f->f40 = 4;
    f->f34 = 1;
    f->f26 = 0;
}

extern "C" void fn_1_1E57CC() {
    void* meta = lbl_1_bss_565DC;
    char* data = lbl_1_data_29C18;
    s32 idx = fn_80056B18(meta);
    fn_800566BC(meta, data + 0x34, 0xF);
    SceneField* f = field(meta, idx);
    fn_8001F2FC(f, 1);
    f->f26 = 0;
    field(meta, idx + 1)->f26 = 0;
    field(meta, idx + 2)->f26 = 0;
    f = field(meta, idx + 3);
    *(u32*)&f->f34 = 4;  // full word at +0x34
    f->f26 = 0;
    typedField4(field(meta, idx + 4), &lbl_802408A8);
    typedField4(field(meta, idx + 5), &lbl_80239490);
    typedField4(field(meta, idx + 6), &lbl_8023ADA8);
    typedField(field(meta, idx + 7), &lbl_80239358);
    field(meta, idx + 8)->f26 = 0;
    typedField(field(meta, idx + 9), &lbl_80239598);
    typedField(field(meta, idx + 10), &lbl_80240A88);
    typedField(field(meta, idx + 11), &lbl_8023ECA0);
    field(meta, idx + 12)->f26 = 0;
    field(meta, idx + 13)->f26 = 0;
    f = field(meta, idx + 14);
    fn_8001F2FC(f, 1);
    f->f26 = 0;
    fn_80056738(meta, data + 0x14C, data + 0x188, data + 0x1C4, idx);
    *(void**)((char*)lbl_1_bss_565DC + 0x3C) = (void*)fn_1_1E5B9C;
}
