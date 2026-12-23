// REL unit .text 0x1E6BC4..0x1E6F54: field setup of the class registered at
// lbl_1_bss_5668C, instantiate function and destructor of
// vvMotionBlurGeometry (vtable lbl_1_data_2A1EC). Names are local placeholders.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

#pragma always_inline on
#pragma inline_depth(16)
struct Rt {
    void** vt;
    u32 rc;
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
Rt* fn_1_19FE2C(void* h);
void fn_8006BD54(void* p, void* chunk);
s32 fn_80056B18(void* meta);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
void* fn_80056674(void* meta, s32 idx);
void fn_80045A94(void* field, int v);
extern void* lbl_1_bss_5668C;
extern char lbl_1_data_29C18[];
}

// Member handle inside objects (destroyed through the object's inline
// destructor chain).
struct RefT {
    Rt* p;
    // The weak deleting destructor mwcc emits for this class is never
    // called (the handle only lives inside objects); it must still resolve.
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~RefT() {
        Rt* o = p;
        if (o) {
            o->rc = o->rc - 1;
            if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
        }
    }
};

// String handle: the pointer is 8 bytes past a header {data, refcount}.
struct StrDeep {
    char* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~StrDeep() {
        if (p) {
            Rt* h = fn_1_19FE2C(this);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
};
struct StrFlat {
    char* p;
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
    ~StrFlat() {
        if (p) {
            Rt* h = (Rt*)(p - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
};

struct Glob {
    u8 pad0[0x390];
    s32 off;
};
extern Glob* lbl_802329D0;

struct ObjBase {
    void** vt;
    u32 rc;
    ObjBase() { __ct__8igObjectFv(this); }
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
};

extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_802155B8[];
extern void* lbl_80218628[];
extern void* lbl_1_data_2A1EC[];

template <class S>
struct ChainA : ObjBase {
    S s;
    ChainA() {
        vt = lbl_1_data_1E2F8;
        s.p = 0;
    }
    ~ChainA() { vt = lbl_1_data_1E2F8; }
};
template <class S>
struct ChainB : ChainA<S> {
    RefT r1, r2;
    ChainB() {
        this->vt = lbl_80219D14;
        r1.p = 0;
        r2.p = 0;
    }
    ~ChainB() { this->vt = lbl_80219D14; }
};
template <class S>
struct ChainC : ChainB<S> {
    u32 pad14, pad18;
    RefT r3;
    ChainC() {
        this->vt = lbl_80218990;
        r3.p = 0;
    }
    ~ChainC() { this->vt = lbl_80218990; }
};

struct ChainD : ChainC<StrDeep> {
    RefT r4;
    ChainD() {
        vt = lbl_802155B8;
        r4.p = 0;
    }
    ~ChainD() { vt = lbl_802155B8; }
};
struct ChainE : ChainD {
    u32 pad24;
    RefT r5;
    ChainE() {
        vt = lbl_80218628;
        r5.p = 0;
    }
    ~ChainE() { vt = lbl_80218628; }
};
struct MotionBlur : ChainE {
    u32 pad2C[10];
    RefT r6;  // 0x54
    MotionBlur() {
        vt = lbl_1_data_2A1EC;
        r6.p = 0;
    }
    ~MotionBlur() { vt = lbl_1_data_2A1EC; }
};

extern "C" {
void* fn_1_1E6D40(MotionBlur* self, short flag);

void fn_1_1E6BC4() {
    void* m = lbl_1_bss_5668C;
    char* str = lbl_1_data_29C18;
    s32 base = fn_80056B18(m);
    fn_800566BC(m, str + 0x460, 5);
    fn_80045A94(fn_80056674(m, base + 1), 1);
    fn_80045A94(fn_80056674(m, base + 2), 2);
    fn_80045A94(fn_80056674(m, base + 3), 3);
    fn_80056738(m, str + 0x4B0, str + 0x4C4, str + 0x4D8, base);
}

s32 fn_1_1E6C78() {
    MotionBlur* p = new MotionBlur;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1E6D40(p, 1);
    return r;
}

void* fn_1_1E6D40(MotionBlur* self, short flag) {
    if (self) {
        self->~MotionBlur();
        if (flag > 0) __dl__8igObjectFPv(self);
    }
    return self;
}
}
