#ifndef REL_VV_SCENE_H
#define REL_VV_SCENE_H

// Shared declarations of the VV scene/renderer/removable classes
// (REL .text 0x1EB888..0x1ECB94). Names are placeholders: only offsets,
// vtable addresses and call targets are verified from the retail code.
#include "rel/vv_particle.h"

typedef unsigned short u16;

extern "C" {
void fn_8006BD54(void* p, void* header);
extern char lbl_801F7788[];
extern char lbl_1_data_1E2F8[];
extern char lbl_1_data_2AE34[];
extern char lbl_1_data_2A5F0[];
extern u32 lbl_80240A60;
extern u32 lbl_8023F728;
extern u32 lbl_80239430;
}

// Meta field description (fn_80056674 result).
struct SceneField {
    u8 pad0[0x26];
    u8 f26;
    u8 pad27[0x34 - 0x27];
    u8 f34;
    u8 pad35[3];
    u32 f38;
    u8 pad3C[4];
    u32 f40;
};

static inline u32 sceneTexType(u32* cache) {
    if (*cache == 0) *cache = fn_800575B0(lbl_802329D0->f34);
    return *cache;
}

// First use of the meta registry: a static local with a guard.
struct Pool58968 {
    u8 pad0[0x505];
    u8 flag;    // 0x505
    s8 guard;   // 0x506
    u8 pad507;
    u32 splitRegister;    // 0x508 (retail lbl_1_bss_58E70)
    u8 pad50C[0x528 - 0x50C];
    u32 splitDispatcher;    // 0x528 (retail lbl_1_bss_58E90)
    u32 splitInfoManager;    // 0x52C (retail lbl_1_bss_58E94)
    u8 pad530[0x560 - 0x530];
    u32 splitInfo;    // 0x560 (retail lbl_1_bss_58EC8)
    u8 pad564[0x57C - 0x564];
    u32 splitRenderer;    // 0x57C (retail lbl_1_bss_58EE4)
    u8 pad580[0x5B4 - 0x580];
    u32 sceneInfoManager;    // 0x5B4 (retail lbl_1_bss_58F1C)
    u8 pad5B8[0x5C0 - 0x5B8];
    u32 sceneInfo;    // 0x5C0 (retail lbl_1_bss_58F28)
    u8 pad5C4[0x5CC - 0x5C4];
    u32 renderer;     // 0x5CC (retail lbl_1_bss_58F34)
    u8 pad5D0[0x5E4 - 0x5D0];
    u32 removable;    // 0x5E4 (retail lbl_1_bss_58F4C)
};
extern "C" Pool58968 lbl_1_bss_58968;

static inline void sceneOnce(Pool58968* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

// Shared base chain of the two small classes: a counted array at +8, its
// length header 8 bytes below the data.
struct ArrayHeader {
    void* pool;
    s32 count;
};
struct ArrayHandle {
    u8* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~ArrayHandle() {
        if (p) {
            ArrayHeader* h = (ArrayHeader*)p - 1;
            if (--h->count == 0) fn_8006BD54(h->pool, h);
        }
    }
};

struct SceneBase : ObjBase {
    ArrayHandle arr;    // 0x08
    SceneBase() {
        vt = (void**)lbl_1_data_1E2F8;
        arr.p = 0;
    }
    ~SceneBase() { vt = (void**)lbl_1_data_1E2F8; }
};

struct SceneMid : SceneBase {
    SceneMid() { vt = (void**)lbl_801F7788; }
    ~SceneMid() { vt = (void**)lbl_801F7788; }
};

struct SceneObj : SceneMid {
    u8 padC[0x18 - 0xC];
    SceneObj() { vt = (void**)lbl_1_data_2AE34; }
    ~SceneObj() { vt = (void**)lbl_1_data_2AE34; }
};

#endif
