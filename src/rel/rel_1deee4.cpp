// REL unit .text 0x1DEEE4..0x1DF1AC: instantiate a 0x58-byte object and its
// deleting destructor (the create function shape of rel_1de670).
// fn_1_1DEEE4 news the object, reads the context word at
// lbl_802329D0+0x390, then calls fn_1_1DEF98(p, 1).
// fn_1_1DEF98(p, flag) destroys the chain (vtables lbl_1_data_29024 ->
// lbl_80218990 -> lbl_80219D14 -> lbl_1_data_1E2F8; RefT at
// +0x38/+0x30/+0x2C/+0x20, +0x1C, +0x10/+0xC, StrDeep at +8) and calls
// __dl__8igObjectFPv when flag > 0. Type and member names are placeholders.

typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Rt {
    void** vt;
    u32 rc;
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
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
            Rt* h = (Rt*)(p - 8);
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
extern void* lbl_1_data_29024[];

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
};
template <class S>
struct ChainB : ChainA<S> {
    RefT r1, r2;
    ChainB() {
        this->vt = lbl_80219D14;
        r1.p = 0;
        r2.p = 0;
    }
};
struct ChainC : ChainB<StrDeep> {
    u32 pad14[2];
    RefT r1C;
    ChainC() {
        this->vt = lbl_80218990;
        r1C.p = 0;
    }
};
struct ClsDeEe4 : ChainC {
    RefT r20;
    u32 pad24[2];
    RefT r2C;
    RefT r30;
    u32 pad34;
    RefT r38;
    u32 pad3C[0x58 - 0x3C];
    ClsDeEe4() {
        vt = lbl_1_data_29024;
        r20.p = 0;
        r2C.p = 0;
        r30.p = 0;
        r38.p = 0;
    }
};

extern "C" ClsDeEe4* fn_1_1DEF98(ClsDeEe4* p, s16 flag);

extern "C" s32 fn_1_1DEEE4() {
    ClsDeEe4* p = new ClsDeEe4;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1DEF98(p, 1);
    return r;
}

extern "C" ClsDeEe4* fn_1_1DEF98(ClsDeEe4* p, s16 flag) {
    if (p) {
        p->vt = lbl_1_data_29024;
        p->r38.~RefT();
        p->r30.~RefT();
        p->r2C.~RefT();
        p->r20.~RefT();
        if (p) {
            p->vt = lbl_80218990;
            p->r1C.~RefT();
            if (p) {
                p->vt = lbl_80219D14;
                p->r2.~RefT();
                p->r1.~RefT();
                if (p) {
                    p->vt = lbl_1_data_1E2F8;
                    p->s.~StrDeep();
                }
            }
        }
        if (flag > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}
