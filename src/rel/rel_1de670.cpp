// REL unit .text 0x1DE670..0x1DE890 (fn_1_1DE670): instantiate a 0x38-byte
// object (the create function shape of rel_1db530).
// igObject base, StrDeep at +8, RefT at +0xC/+0x10, a RefT at +0x1C and two
// at +0x24/+0x2C; vtable chain lbl_1_data_1E2F8 -> lbl_80219D14 ->
// lbl_80218990 -> lbl_1_data_29208. Reads the context word at
// lbl_802329D0+0x390 between construction and destruction (the INSTANTIATE
// shape). Type and member names are local placeholders.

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
extern void* lbl_1_data_29208[];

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
    u32 pad20;
    ChainC() {
        this->vt = lbl_80218990;
        r1C.p = 0;
    }
};
struct ClsDe670 : ChainC {
    RefT r24;
    u32 pad28;
    RefT r2C;
    u32 pad30[2];
    ClsDe670() {
        vt = lbl_1_data_29208;
        r24.p = 0;
        r2C.p = 0;
    }
};

extern "C" s32 fn_1_1DE670() {
    ClsDe670* p = new ClsDe670;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p) {
        p->vt = lbl_1_data_29208;
        p->r2C.~RefT();
        p->r24.~RefT();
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
        __dl__8igObjectFPv(p);
    }
    return r;
}
