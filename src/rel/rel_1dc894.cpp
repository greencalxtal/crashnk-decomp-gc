// REL unit .text 0x1DC894..0x1DCA70 (fn_1_1DC894): instantiate
// vvWRippleStorage (the create function passed to fn_80057240 by
// vvWRippleStorage_getMetaObject). 0x5C-byte object: igObject base, StrDeep
// at +8, RefT at +0xC/+0x10/+0x1C, self-linked node pairs at +0x44/+0x4C,
// vtable chain lbl_1_data_1E2F8 -> lbl_80219D14 -> lbl_80218990 ->
// lbl_1_data_28874. Reads the context word at lbl_802329D0+0x390 between
// construction and destruction (the INSTANTIATE shape of rel_1d4aec.cpp).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same allocation,
// construction, reads and teardown; GC/2.7 folds the StrDeep header access
// onto the data pointer where retail materialises it (the known fold).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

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
Rt* fn_1_19FE2C(void* h);
void fn_8006BD54(void* block, void* header);
}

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

struct Glob {
    char pad0[0x390];
    s32 off;
};
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_28874[];

struct ObjBase {
    void** vt;
    u32 rc;
    ObjBase() { __ct__8igObjectFv(this); }
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
};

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
struct ChainC : ChainB<StrDeep> {
    u32 pad14, pad18;
    RefT r3;
    ChainC() {
        this->vt = lbl_80218990;
        r3.p = 0;
    }
    ~ChainC() { this->vt = lbl_80218990; }
};
struct ClsRipple : ChainC {
    char pad20[0x44 - 0x20];
    void* f44;
    void* f48;
    void* f4C;
    void* f50;
    char pad54[0x5C - 0x54];
    ClsRipple() {
        vt = lbl_1_data_28874;
        f44 = 0;
        f48 = 0;
        f44 = &f44;
        f48 = &f44;
        f4C = 0;
        f50 = 0;
        f4C = &f4C;
        f50 = &f4C;
    }
    ~ClsRipple() { vt = lbl_1_data_28874; }
};

extern "C" s32 fn_1_1DC894() {
    ClsRipple* p = new ClsRipple;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
