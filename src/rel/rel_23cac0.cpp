// REL unit .text 0x23CAC0..0x23CC14
// (vvIgArenaMemoryPoolExceptionWrapper_getMetaObject):
// builds the class meta object through fn_80057240 into a
// refcounted handle. Same shape as GET_META in rel_17a654.cpp;
// arguments (slot, parent, parent slot, accessor, name, size;
// stack: instantiate, unused, fields, unused, extra) read from
// the retail registers.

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
void igArenaMemoryPool_getMetaObject();
void fn_1_19F4F8();
void fn_1_23C948();
void fn_1_23CC14();
void fn_1_23CC68();
}

struct Ref {
    Rt* p;
};

extern "C" void fn_80057240(Ref* out, int zero, void* slot, void* parent, void* parentSlot, void* accessor,
                           void* name, u32 size, void* instantiate, int z1, void* fields,
                           void* a14, void* a18);

struct Pool {
    u8 pad0[0x91];
    u8 flag;
    s8 guard;
    u8 pad1[0x1D];
    Rt* slot;
};
extern u8 lbl_1_bss_653E0[];
extern char lbl_1_data_342F0[];
extern char lbl_1_data_342F8[];

static inline void metaOnce(Pool* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" void vvIgArenaMemoryPoolExceptionWrapper_getMetaObject(Ref* out) {
    Pool* pool = (Pool*)lbl_1_bss_653E0;
    metaOnce(pool);
    Rt* v[2];
    fn_80057240((Ref*)v, 0, (void*)&pool->slot, (void*)igArenaMemoryPool_getMetaObject,
                        (void*)fn_1_19F4F8, (void*)fn_1_23CC14, (void*)lbl_1_data_342F8, 0xB8,
                        (void*)fn_1_23C948, 0, (void*)fn_1_23CC68, 0, (void*)lbl_1_data_342F0);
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
