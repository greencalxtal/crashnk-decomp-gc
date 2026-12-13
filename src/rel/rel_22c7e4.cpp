// REL unit .text 0x22C7E4..0x22C938 (vvLightingInfoManager_getMetaObject): getMetaObject via fn_80057240.
// Generated from retail register setup (r5 slot pool+offset, r6 parent, r7 parent slot,
// r8 accessor, r9 name, r10 size; stack instantiate/z/fields/a14/a18); body as in rel_20f9e8.cpp.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;

extern "C" void fn_800590E4(void* p);

struct Rt {
    void** vt;
    u32 rc;
    void release() {
        rc = rc - 1;
        if ((rc & 0x7FFFFF) == 0) fn_800590E4(this);
    }
};

extern "C" {
void fn_800590E4(void* p);
void igInfoManager_getMetaObject();
void fn_1_19F144();
void fn_1_22C938();
void fn_1_22C65C();
void fn_1_X0022C98C();
}

struct Ref { Rt* p; };

extern "C" void fn_80057240(Ref* out, int zero, void* slot, void* parent, void* parentSlot, void* accessor,
                           void* name, u32 size, void* instantiate, int z1, void* fields,
                           void* a14, void* a18);

struct Pool {
    u8 pad0[1097];
    u8 flag;
    s8 guard;
    u8 pad1[1164 - 1099];
    Rt* slot;
};
extern u8 lbl_1_bss_604D8[];
extern char lbl_1_data_33114[];
extern char lbl_1_data_33108[];

static inline void metaOnce(Pool* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" void vvLightingInfoManager_getMetaObject(Ref* out) {
    Pool* pool = (Pool*)lbl_1_bss_604D8;
    metaOnce(pool);
    Rt* v[2];
    fn_80057240((Ref*)v, 0, (void*)&pool->slot, (void*)igInfoManager_getMetaObject,
                        (void*)fn_1_19F144, (void*)fn_1_22C938, (void*)lbl_1_data_33114, 32,
                        (void*)fn_1_22C65C, 0, (void*)fn_1_X0022C98C, (void*)0, (void*)lbl_1_data_33108);
    v[1] = v[0];
    if (v[1]) v[1]->rc = v[1]->rc + 1;
    if (v[0]) {
        v[0]->rc = v[0]->rc - 1;
        if ((v[0]->rc & 0x7FFFFF) == 0) fn_800590E4(v[0]);
    }
    out->p = v[1];
    if (out->p) out->p->rc = out->p->rc + 1;
    if (v[1]) v[1]->release();
}
