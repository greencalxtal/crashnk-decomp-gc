// REL unit .text 0x1E6F7C (vvMotionBlurGeometry_getMetaObject): getMetaObject via fn_80057240.
// Generated from retail register setup (r5 slot pool+1100, r6 parent, r7 parent slot,
// r8 accessor, r9 name, r10 size; stack instantiate/z/fields/a14/a18); body as in rel_1dff48.cpp.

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
void fn_1_ECF20();
void fn_1_1E70D8();
void fn_1_1E6C78();
void fn_1_1E712C();
void fn_1_1E7228();
}

struct Ref { Rt* p; };

extern "C" void fn_80057240(Ref* out, int zero, void* slot, void* parent, void* parentSlot, void* accessor,
                           void* name, u32 size, void* instantiate, int z1, void* fields,
                           void* a14, void* a18);

struct Pool {
    u8 pad0[873];
    u8 flag;
    s8 guard;
    u8 pad1[1100 - 875];
    Rt* slot;
};
extern u8 lbl_1_bss_56258[];
extern char fn_80112058[];
extern char lbl_1_data_2A10C[];
extern char lbl_1_data_2A104[];

static inline void metaOnce(Pool* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" void vvMotionBlurGeometry_getMetaObject(Ref* out) {
    Pool* pool = (Pool*)lbl_1_bss_56258;
    metaOnce(pool);
    Rt* v[2];
    fn_80057240((Ref*)v, 0, (void*)&pool->slot, (void*)fn_80112058,
                        (void*)fn_1_ECF20, (void*)fn_1_1E70D8, (void*)lbl_1_data_2A10C, 88,
                        (void*)fn_1_1E6C78, 0, (void*)fn_1_1E712C, (void*)fn_1_1E7228, (void*)lbl_1_data_2A104);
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
