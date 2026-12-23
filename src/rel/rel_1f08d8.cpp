// REL unit .text 0x1F08D8 (vvAtmPrec_getMetaObject): getMetaObject via fn_80057240.
// Generated from retail register setup (r5 slot pool+844, r6 parent, r7 parent slot,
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
void igGroup_getMetaObject();
void fn_1_E9364();
void fn_1_1F0A34();
void fn_1_1F06D8();
void fn_1_1F0A88();
void fn_1_1F0BB8();
}

struct Ref { Rt* p; };

extern "C" void fn_80057240(Ref* out, int zero, void* slot, void* parent, void* parentSlot, void* accessor,
                           void* name, u32 size, void* instantiate, int z1, void* fields,
                           void* a14, void* a18);

struct Pool {
    u8 pad0[785];
    u8 flag;
    s8 guard;
    u8 pad1[844 - 787];
    Rt* slot;
};
extern u8 lbl_1_bss_58FD8[];
extern char lbl_1_data_2B610[];
extern char lbl_1_data_2B608[];

static inline void metaOnce(Pool* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" void vvAtmPrec_getMetaObject(Ref* out) {
    Pool* pool = (Pool*)lbl_1_bss_58FD8;
    metaOnce(pool);
    Rt* v[2];
    fn_80057240((Ref*)v, 0, (void*)&pool->slot, (void*)igGroup_getMetaObject,
                        (void*)fn_1_E9364, (void*)fn_1_1F0A34, (void*)lbl_1_data_2B610, 212,
                        (void*)fn_1_1F06D8, 0, (void*)fn_1_1F0A88, (void*)fn_1_1F0BB8, (void*)lbl_1_data_2B608);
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
