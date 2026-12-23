#ifndef REL_VV_PARTICLE_H
#define REL_VV_PARTICLE_H

// Shared helpers of the VV particle array classes (REL .text 0x228858..0x2295AC).
// Names are placeholders: only offsets, vtable addresses and call targets are
// verified from the retail code.

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned long u32;
typedef signed long s32;

struct Rt {
    void** vt;
    u32 rc;
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
}

// Refcounted handle: copy and assignment add a reference, the destructor
// releases it.
struct Ref {
    Rt* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    Ref() { p = 0; }
    Ref(const Ref& o) {
        p = o.p;
        if (p) p->rc = p->rc + 1;
    }
    Ref& operator=(const Ref& o) {
        p = o.p;
        if (p) p->rc = p->rc + 1;
        return *this;
    }
    ~Ref() {
        if (p) {
            p->rc = p->rc - 1;
            if ((p->rc & 0x7FFFFF) == 0) fn_800590E4(p);
        }
    }
};

// Member handle inside objects (released by the object's destructor chain).
struct RefT {
    Rt* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~RefT() {
        Rt* o = p;
        if (o) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

struct Glob {
    u8 pad0[8];
    s32 off8;       // 0x08 (offset table of lbl_8023973C)
    u8 pad0C[0x34 - 0xC];
    u32 f34;
    u8 pad38[0x390 - 0x38];
    s32 off;
};
extern "C" Glob* lbl_802329D0;

struct ObjBase {
    void** vt;
    u32 rc;
    ObjBase() { __ct__8igObjectFv(this); }
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
};

extern "C" {
extern void* lbl_80210424[];
Ref fn_80057240(int zero, void* slot, void* parent, void* parentSlot, void* accessor,
                const char* name, u32 size, void* instantiate, int z1, void* fields, void* a14,
                void* a18);
#ifdef VV_FIND_ONE_ARG // caller leaves r4 stale
s32 fn_80056B18(void* meta);
#else
s32 fn_80056B18(void* meta, const char* name);
#endif
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
u8* fn_80056674(void* meta, s32 idx);
u32 fn_800575B0(u32 x);
}

// Base of both particle array classes: five handles (+8 +28 +2C +30 +44).
struct ParticleBase : ObjBase {
    RefT r8;
    u8 pad0C[0x1C];
    RefT r28, r2C, r30;
    u8 pad34[0x10];
    RefT r44;
    ParticleBase() {
        vt = lbl_80210424;
        r8.p = 0;
        r28.p = 0;
        r2C.p = 0;
        r30.p = 0;
        r44.p = 0;
    }
    ~ParticleBase() { vt = lbl_80210424; }
};

// First use of the meta registry in this TU: a static local with a guard.
struct Pool5F900 {
    u8 pad0[0x369];
    u8 flag;    // 0x369
    s8 guard;   // 0x36A
    u8 pad36B[0x378 - 0x36B];
    Rt* slots[16];    // 0x378
};
extern "C" Pool5F900 lbl_1_bss_5F900;
static inline void metaOnce(Pool5F900* b) {
    if (b->guard == 0) {
        b->flag = 0;
        b->guard = 1;
    }
    if (b->flag == 0) b->flag = 1;
}

#endif
