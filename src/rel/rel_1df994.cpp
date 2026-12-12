// REL unit .text 0x1DF994..0x1DFAE0 (igColorAttrListList_getMetaObject):
// builds the class meta object through fn_80057240 into a refcounted handle.
// Same shape as GET_META in rel_1d4aec.cpp; the arguments are read from the
// retail registers (r5 slot, r6 parent, r7 parent slot, r8 accessor, r9 name,
// r10 size; stack: instantiate, unused, fields, unused, extra table).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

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
void __dl__8igObjectFPv(void* p);
void igObjectList_getMetaObject();
void fn_1_17B238();
void fn_1_1DFAE0();
void fn_1_1DF8D4();
}

// Refcounted handle returned through a hidden first argument; the
// copy/addref/release sequence is written out by hand (IG_META_RETURN in
// ig/ig_twins.h) so no destructor is emitted for this TU.
struct Ref {
    Rt* p;
};

extern "C" void fn_80057240(Ref* out, int zero, void* slot, void* parent, void* parentSlot, void* accessor,
                            void* name, u32 size, void* instantiate, int z1, void* fields,
                            void* a14, void* a18);

struct Pool54E00 {
    u8 pad0[0x2E9];
    u8 flag;    // 0x2E9
    s8 guard;   // 0x2EA
    u8 pad1[0x368 - 0x2EB];
    Rt* slot;   // 0x368
};
extern u8 lbl_1_bss_54E00[];
extern char lbl_1_data_28C9C[];
extern char lbl_1_data_28C94[];

static inline void metaOnce(Pool54E00* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" void igColorAttrListList_getMetaObject(Ref* out) {
    Pool54E00* pool = (Pool54E00*)lbl_1_bss_54E00;
    metaOnce(pool);
    Rt* v[2];
    fn_80057240((Ref*)v, 0, (void*)&pool->slot, (void*)igObjectList_getMetaObject,
                (void*)fn_1_17B238, (void*)fn_1_1DFAE0, (void*)lbl_1_data_28C9C, 0x14,
                (void*)fn_1_1DF8D4, 0, (void*)0, (void*)0, (void*)lbl_1_data_28C94);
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
