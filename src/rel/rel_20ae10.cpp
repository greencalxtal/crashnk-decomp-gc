// REL unit .text 0x20AE10..0x20B128: destructor chain for the 0x50-byte
// vvGCEnvMapShader object from rel_20ac40: fn_1_20AE10 (outer, calls
// fn_1_20AF04) and fn_1_1F72B8-style inner teardown fn_1_20AF04.
// Verified against the retail disassembly; shapes as in rel_1e5be8.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same vtable stores,
// releases and the fn_8006BD54 string release; GC/2.7 lays out the
// nested destructor checks differently.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Rt { void** vt; u32 rc; };

extern "C" {
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
extern void* lbl_80218990[];
extern void* lbl_80219D14[];
extern void* lbl_8021B000[];
extern void* lbl_8021B600[];
extern void* lbl_1_data_1E2F8[];
extern void* lbl_1_data_2E940[];
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void releaseStr(void* ptr) {
    if (ptr) {
        Rt* h = (Rt*)((char*)ptr - 8);
        u32 n = h->rc - 1;
        h->rc = n;
        if (n == 0) fn_8006BD54(h->vt, h);
    }
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8;  // +0x08
    void* fC;  // +0x0C
    void* f10; // +0x10
    u8 pad14[0x1C - 0x14];
    void* f1C; // +0x1C
    u8 pad20[0x24 - 0x20];
    void* f24; // +0x24
    void* f28; // +0x28
    void* f2C; // +0x2C
    void* f30; // +0x30
    void* f34; // +0x34
    void* f38; // +0x38
    void* f3C; // +0x3C
};

extern "C" Obj* fn_1_20AF04(Obj* p, s16 flag);

extern "C" Obj* fn_1_20AE10(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_1_data_2E940;
        releaseRef((Rt*)p->f3C);
        releaseRef((Rt*)p->f38);
        releaseRef((Rt*)p->f34);
        fn_1_20AF04(p, 0);
        if (flag > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}

extern "C" Obj* fn_1_20AF04(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_8021B600;
        releaseRef((Rt*)p->f30);
        releaseRef((Rt*)p->f2C);
        releaseRef((Rt*)p->f28);
        releaseRef((Rt*)p->f24);
        p->vt = lbl_8021B000;
        p->vt = lbl_80218990;
        releaseRef((Rt*)p->f1C);
        p->vt = lbl_80219D14;
        releaseRef((Rt*)p->f10);
        releaseRef((Rt*)p->fC);
        p->vt = lbl_1_data_1E2F8;
        releaseStr(p->f8);
        if (flag > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}
