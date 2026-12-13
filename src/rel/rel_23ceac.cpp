// REL unit .text 0x23CEAC..0x23D000
// (vvIgMallocMemoryPoolExceptionWrapper_getMetaObject):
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
void igMallocMemoryPool_getMetaObject();
void fn_1_23D054();
void fn_1_23CD34();
void fn_1_23D000();
void fn_1_23D064();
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
    u8 pad1[0x29];
    Rt* slot;
};
extern u8 lbl_1_bss_653E0[];
extern char lbl_1_data_34350[];
extern char lbl_1_data_34358[];

static inline void metaOnce(Pool* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" void vvIgMallocMemoryPoolExceptionWrapper_getMetaObject(Ref* out) {
    Pool* pool = (Pool*)lbl_1_bss_653E0;
    metaOnce(pool);
    Rt* v[2];
    fn_80057240((Ref*)v, 0, (void*)&pool->slot, (void*)igMallocMemoryPool_getMetaObject,
                        (void*)fn_1_23D054, (void*)fn_1_23D000, (void*)lbl_1_data_34358, 0x90,
                        (void*)fn_1_23CD34, 0, (void*)fn_1_23D064, 0, (void*)lbl_1_data_34350);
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
