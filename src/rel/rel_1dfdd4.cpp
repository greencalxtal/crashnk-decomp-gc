// REL unit .text 0x1DFDD4..0x1DFF20: fn_1_1DFDD4 lazily builds the pooled
// value at lbl_1_bss_55170 through fn_80054328 over the string table at
// lbl_1_data_28900 (+0x3E8/+0x3D8/+0x3E0, count 2) and returns it;
// fn_1_1DFE30 instantiates a 0x20-byte object (igObject base, vtable
// lbl_1_data_28DC4, RefT handles at +0x10/+0x14), reads the context word at
// lbl_802329D0+0x390 and destroys it (the create function passed to
// fn_80057240 by vvAlphaInterpolator_getMetaObject).
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same lazy build and
// instantiate/teardown; GC/2.7 rematerialises the string-table base in
// fn_1_1DFDD4 and emits the weak deleting destructor for Cls.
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
u32 fn_80054328(void* a, void* b, void* c, int n);
extern u32 lbl_1_bss_55170;
extern char lbl_1_data_28900[];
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

struct Glob {
    char pad0[0x390];
    s32 off;
};
extern Glob* lbl_802329D0;
extern void* lbl_1_data_28DC4[];

struct ObjBase {
    void** vt;
    u32 rc;
    ObjBase() { __ct__8igObjectFv(this); }
    static void* operator new(u32 sz) { return __nw__8igObjectFUlP12igMemoryPool(sz, 0); }
    static void operator delete(void* p) { __dl__8igObjectFPv(p); }
};

struct Cls : ObjBase {
    u32 pad8, padC;
    RefT r10;
    RefT r14;
    u32 pad18;
    Cls() {
        vt = lbl_1_data_28DC4;
        r10.p = 0;
        r14.p = 0;
    }
    ~Cls() { vt = lbl_1_data_28DC4; }
};

extern "C" {
u32 fn_1_1DFDD4() {
    if (lbl_1_bss_55170 == 0) {
        lbl_1_bss_55170 = fn_80054328(lbl_1_data_28900 + 0x3E8, lbl_1_data_28900 + 0x3D8,
                                      lbl_1_data_28900 + 0x3E0, 2);
    }
    return lbl_1_bss_55170;
}

s32 fn_1_1DFE30() {
    Cls* p = new Cls;
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    delete p;
    return r;
}
}
