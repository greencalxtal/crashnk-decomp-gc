// Engine unit .text 0x80113868..0x80113974: fn_80113868 sets up the field
// registered for a class (name table at lbl_80218A18, cached value in
// lbl_80240A78); fn_80113938 forwards a virtual call (vf_054) between the
// objects held by two handles. Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

struct FieldDesc {
    igU8 _00[0x24];
    igU8 flag24;  // 0x24
    igU8 _25[0x34 - 0x25];
    igU8 flag34;  // 0x34
    igU8 _35[0x38 - 0x35];
    void* ptr38;  // 0x38
};

struct SetupContext {
    igU8 _00[0x34];
    void* _34; // argument of fn_800575B0
};

extern "C" {
extern void* lbl_802408D8;   // meta object of the class
extern igU8 lbl_80218A18[];  // field names: +0x10, +0x20, +0x24, +0x28
extern igU32 lbl_80240A78;   // cached value, 0 until first use
extern SetupContext* lbl_802329D0;

igS32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, igS32 n);
void* fn_80056674(void* meta, igS32 index);
void* fn_800575B0(void* p);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, igS32 idx);

void fn_80113868(void);
void* fn_80113938(void* a, void* b);
}

static inline void* vcall(void* o, igU32 off, void* a = 0) {
    return ((void* (*)(void*, void*))(((void**)*(void***)o)[off / 4]))(o, a);
}

extern "C" {

void fn_80113868(void) {
    void* meta = lbl_802408D8;
    igS32 idx = fn_80056B18(meta);
    fn_800566BC(meta, (const char*)(lbl_80218A18 + 0x10), 1);
    FieldDesc* f = (FieldDesc*)fn_80056674(meta, idx);
    if (lbl_80240A78 == 0)
        lbl_80240A78 = (igU32)fn_800575B0(lbl_802329D0->_34);
    f->ptr38 = (void*)lbl_80240A78;
    f->flag24 = 3;
    f->flag34 = 1;
    fn_80056738(meta, (const char*)(lbl_80218A18 + 0x20), (const char*)(lbl_80218A18 + 0x24),
                (const char*)(lbl_80218A18 + 0x28), idx);
}

/* Calls vf_054 of the object held in *a's +8 with the one held in *b's +8. */
void* fn_80113938(void* a, void* b) {
    void* oa = *(void**)((igU8*)*(void**)a + 8);
    void* ob = *(void**)((igU8*)*(void**)b + 8);
    return vcall(oa, 0x54, ob);
}

}
