// REL unit .text 0x1F31A4 (fn_1_1F31A4): instantiate via igObject pool allocation.
// Generated from the retail ctor/dtor store and release sequence (manual Obj shape
// as in rel_1dac78.cpp); body verified call-by-call against the retail asm.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same allocation, stores,
// releases and calls; GC/2.7 lays the nested destructor checks out
// differently from retail's class-destructor chain (and rematerialises
// the fields-init string-table base in the fields functions).

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Rt { void** vt; u32 rc; };

struct Glob {
    u8 pad00[0x34];
    void* at34;
    u8 pad38[0x390 - 0x38];
    s32 off;
};

extern "C" {
void* __nw__8igObjectFUlP12igMemoryPool(u32 size, int pool);
void __ct__8igObjectFv(void* self);
void __dl__8igObjectFPv(void* p);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* header);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_2BE20[];
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8; // +0x8
    void* fC; // +0xC
    void* f10; // +0x10
    u8 pad14[28 - 20]; // +0x14
    void* f1C; // +0x1C
    u8 pad20[116 - 32]; // +0x20
    void* f74; // +0x74
    u8 pad78[148 - 120]; // +0x78
    void* f94; // +0x94
};

extern "C" s32 fn_1_1F31A4() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(152, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_80219D14;
        p->fC = 0;
        p->f10 = 0;
        p->vt = lbl_80218990;
        p->f1C = 0;
        p->vt = lbl_1_data_2BE20;
        p->f74 = 0;
        p->f94 = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2BE20;
        releaseRef((Rt*)p->f94);
        releaseRef((Rt*)p->f74);
        p->vt = lbl_80218990;
        releaseRef((Rt*)p->f1C);
        p->vt = lbl_80219D14;
        releaseRef((Rt*)p->f10);
        releaseRef((Rt*)p->fC);
        p->vt = lbl_1_data_1E2F8;
        if (p->f8) {
            Rt* h = (Rt*)((char*)p->f8 - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
        __dl__8igObjectFPv(p);
    }
    return r;
}
