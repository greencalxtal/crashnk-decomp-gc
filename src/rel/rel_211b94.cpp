// REL unit .text 0x211B94..0x211DA8: igGamecubeWaveFile meta field
// registration and igGamecubeStreamingSource instantiate.
// Names are placeholders: only offsets, symbols and callees are verified.
#define VV_FIND_ONE_ARG // fn_80056B18: retail leaves r4 stale
#include "rel/vv_volume.h"

extern "C" {
extern void* lbl_1_bss_5D4D0[];  // meta object
extern u32 lbl_80232F98;
extern char lbl_1_data_30454[];
extern char lbl_1_data_307F0[];
extern char lbl_1_data_30A50[];
}

struct StreamA : ObjBase {
    RefT r8;
    u32 fC;
    u8 pad10[0x18 - 0x10];
    StreamA() {
        vt = (void**)lbl_1_data_30454;
        r8.p = 0;
        fC = 0;
    }
    ~StreamA() { vt = (void**)lbl_1_data_30454; }
};

// Like ArrayHandle, but the count is read through the data pointer.
struct StreamArray {
    u8* p;
    ~StreamArray() {
        if (p) {
            ArrayHeader* h = (ArrayHeader*)(p - 8);
            u32 n = h->count - 1;
            h->count = n;
            // retail also passes the header in r4
            if (n == 0) ((void (*)(void*, void*))fn_8006BD54)(h->pool, h);
        }
    }
};

struct StreamB : StreamA {
    u32 f18;
    StreamArray arr;  // 0x1C
    StreamB() {
        vt = (void**)lbl_1_data_307F0;
        f18 = 0;
        arr.p = 0;
    }
    ~StreamB() { vt = (void**)lbl_1_data_307F0; }
};

struct StreamC : StreamB {
    u8 pad20[0x28 - 0x20];
    StreamC() { vt = (void**)lbl_1_data_30A50; }
    ~StreamC() { vt = (void**)lbl_1_data_30A50; }
};

static inline void* meta(void** p) { return *p; }

#pragma opt_propagation off
extern "C" void fn_1_211B94() {
    char* str = lbl_1_data_2F010;
    void* m = meta(lbl_1_bss_5D4D0);
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0xB6C, 4);
    SceneField* f = (SceneField*)fn_80056674(m, idx);
    f->f38 = sceneTexType(&lbl_80232F98);
    f->f34 = 1;
    u8* last = fn_80056674(m, idx + 3);
    *(unsigned short*)(last + 0x14) = 0x60;
    fn_80056738(m, str + 0xBA8, str + 0xBB8, str + 0xBC8, idx);
}
#pragma opt_propagation reset

extern "C" s32 fn_1_211C74() {
    StreamC* p = new StreamC;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
