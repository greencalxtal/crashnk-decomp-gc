// REL unit .text 0x19632C..0x196480 (fn_1_19632C): builds the class meta
// object through fn_80057240 into a refcounted handle. Same shape as
// rel_18a390.cpp / rel_17a654.cpp; arguments (slot at pool+0x488,
// parent igInfo_getMetaObject, parent slot fn_1_1803D8, accessor fn_1_196480, name lbl_1_data_20FA4,
// size 0x18; stack: instantiate fn_1_1961D8, unused, fields fn_1_1964D4,
// unused 0, extra lbl_1_data_20F9C) read from the retail registers.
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
void igInfo_getMetaObject();
void fn_1_1803D8();
void fn_1_196480();
void fn_1_1961D8();
void fn_1_1964D4();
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

struct Pool {
    u8 pad0[0x1E9];
    u8 flag;
    s8 guard;
    u8 pad1[0x29D];
    Rt* slot;
};
extern u8 lbl_1_bss_49DC8[];
extern char lbl_1_data_20FA4[];
extern char lbl_1_data_20F9C[];

static inline void metaOnce(Pool* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

extern "C" void fn_1_19632C(Ref* out) {
    Pool* pool = (Pool*)lbl_1_bss_49DC8;
    metaOnce(pool);
    Rt* v[2];
    fn_80057240((Ref*)v, 0, (void*)&pool->slot, (void*)igInfo_getMetaObject,
                        (void*)fn_1_1803D8, (void*)fn_1_196480, (void*)lbl_1_data_20FA4, 24,
                        (void*)fn_1_1961D8, 0, (void*)fn_1_1964D4, (void*)0, (void*)lbl_1_data_20F9C);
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
