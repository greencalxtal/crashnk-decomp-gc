// REL unit .text 0x19FBD8..0x19FE2C (fn_1_19FBD8): igObject instantiate.
// Allocates 0xA0 bytes through __nw__8igObjectFUlP12igMemoryPool, constructs the
// vtable chain (lbl_1_data_1E2F8, lbl_80219D14, lbl_80218990, lbl_8021D170, lbl_1_data_2568C), reads the word at the meta-driven
// offset (*(void**)lbl_802329D0 + 0x390), then destroys the object through
// the release chain and __dl__8igObjectFPv; returns the word read.
//
// EQUIVALENT: same calls, vtable stores and releases; register
// allocation differs from retail (cf. equiv_1888b0).
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, void* pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* self);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
void fn_800A66FC(void* m);
void* fn_1_19FE2C(u32* p);
extern char lbl_1_data_1E2F8;
extern char lbl_80219D14;
extern char lbl_80218990;
extern char lbl_8021D170;
extern char lbl_1_data_2568C;
extern void* lbl_802329D0;
}

struct RefObj {
    void* vt;
    u32 refs;  // 0x04
};

struct Obj {
    void* vt;  // 0x00
    u8 pad4[0x4];
    void* f8;  // 0x8
    void* fC;  // 0xC
    void* f10;  // 0x10
    u8 pad14[0x8];
    void* f1C;  // 0x1C
    void* f20;  // 0x20
    u8 pad24[0x40];
    void* f64;  // 0x64
    void* f68;  // 0x68
};

extern "C" void* fn_1_19FBD8() {
    Obj* o = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0xA0, 0);
    if (o != 0) {
        __ct__8igObjectFv(o);
        o->vt = &lbl_1_data_1E2F8;
        o->f8 = 0;
        o->vt = &lbl_80219D14;
        o->fC = 0;
        o->f10 = 0;
        o->vt = &lbl_80218990;
        o->f1C = 0;
        o->vt = &lbl_8021D170;
        fn_800A66FC((char*)o + 0x20);
        o->f64 = 0;
        o->f68 = 0;
        o->vt = &lbl_1_data_2568C;
    }
    void* result = *(void**)((char*)o + *(u32*)((char*)lbl_802329D0 + 0x390));
    if (o != 0) {
        o->vt = &lbl_1_data_2568C;
        if (o != 0) {
            o->vt = &lbl_8021D170;
            if (&o->f68 != 0) {
                    RefObj* r = (RefObj*)o->f68;
                    if (r != 0) {
                        r->refs = r->refs - 1;
                        if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
                    }
            }
            if (&o->f64 != 0) {
                    RefObj* r = (RefObj*)o->f64;
                    if (r != 0) {
                        r->refs = r->refs - 1;
                        if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
                    }
            }
            if (o != 0) {
                o->vt = &lbl_80218990;
                if (&o->f1C != 0) {
                        RefObj* r = (RefObj*)o->f1C;
                        if (r != 0) {
                            r->refs = r->refs - 1;
                            if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
                        }
                }
                if (o != 0) {
                    o->vt = &lbl_80219D14;
                    if (&o->f10 != 0) {
                            RefObj* r = (RefObj*)o->f10;
                            if (r != 0) {
                                r->refs = r->refs - 1;
                                if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
                            }
                    }
                    if (&o->fC != 0) {
                            RefObj* r = (RefObj*)o->fC;
                            if (r != 0) {
                                r->refs = r->refs - 1;
                                if ((r->refs & 0x7FFFFF) == 0) fn_800590E4(r);
                            }
                    }
                    if (o != 0) {
                        o->vt = &lbl_1_data_1E2F8;
                        if (&o->f8 != 0 && o->f8 != 0) {
                            u32* h = (u32*)fn_1_19FE2C((u32*)&o->f8);
                            u32 n = h[1] - 1;
                            h[1] = n;
                            if (n == 0) fn_8006BD54((void*)h[0], (void*)h);
                        }
                    }
                }
            }
        }
        __dl__8igObjectFPv(o);
    }
    return result;
}

extern "C" void* fn_1_19FE2C(u32* p) {
    return (void*)(*p - 8);
}
