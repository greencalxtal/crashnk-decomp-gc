// REL unit .text 0x17CDC8..0x17D00C: vvInstancedNode field registration and fn_1_17CF54.
#define VV_FIND_ONE_ARG
#include "rel/vv_particle.h"

extern "C" {
extern u32* lbl_1_bss_4971C;
extern u32 lbl_1_bss_49734;
extern u32 lbl_80240A78;
extern u32 lbl_8023ECA0;
extern char lbl_1_data_1E678[];
Rt* fn_80100948(int x);
void fn_80057158(void (*getMeta)(Ref*));
void vvInstancedNode_getMetaObject(Ref* out);
void fn_801361BC(void* obj, void* meta, void* fn);
void fn_1_17D00C();
}

// Lazily created type id.
static inline u32 typeId(u32& id) {
    if (id == 0) id = fn_800575B0(lbl_802329D0->f34);
    return id;
}

extern "C" void fn_1_17CDC8() {
    void* m = lbl_1_bss_4971C;
    char* str = lbl_1_data_1E678;
    s32 idx = fn_80056B18(m);
    fn_800566BC(m, str + 0x188, 5);
    u8* f = fn_80056674(m, idx);
    *(u32*)(f + 0x38) = typeId(lbl_80240A78);
    f[0x34] = 1;
    fn_80056674(m, idx + 1)[0x34] = 1;
    f = fn_80056674(m, idx + 3);
    *(u32*)(f + 0x38) = typeId(lbl_8023ECA0);
    f[0x34] = 1;
    f = fn_80056674(m, idx + 4);
    *(u32*)(f + 0x38) = typeId(lbl_1_bss_49734);
    f[0x34] = 1;
    f[0x26] = 0;
    fn_80056738(m, str + 0x1E8, str + 0x1FC, str + 0x210, idx);
}

// Counted handle built from a raw pointer.
struct Hold {
    Rt* p;
    Hold(Rt* o) : p(o) {
        if (p) p->rc = p->rc + 1;
    }
    ~Hold() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};

static inline u32* instancedNodeMeta() {
    if (lbl_1_bss_4971C == 0 || (lbl_1_bss_4971C[9] & 4) == 0) {
        fn_80057158(vvInstancedNode_getMetaObject);
    }
    return lbl_1_bss_4971C;
}

extern "C" void fn_1_17CF54() {
    Hold h(fn_80100948(0));
    Rt* o = h.p;
    fn_801361BC(o, instancedNodeMeta(), (void*)fn_1_17D00C);
}
