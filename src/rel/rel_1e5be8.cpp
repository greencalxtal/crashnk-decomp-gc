// REL unit .text 0x1E5BE8 (fn_1_1E5BE8): instantiate via igObject pool allocation.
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
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_80006FAC(void* ptr, void* fn, int a, int b);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_2A348[];
extern void* lbl_1_data_2A430[];
void fn_1_1E61FC();
void fn_1_41280();
void fn_1_1E61F0();
void fn_1_412F4();
void fn_1_1E61E4();
void fn_1_128F8();
void fn_1_1E61D8();
void fn_1_1E6164();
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
    u8 pad8[76 - 8]; // +0x8
    void* f4C; // +0x4C
    u8 pad50[84 - 80]; // +0x50
    void* f54; // +0x54
    void* f58; // +0x58
    void* f5C; // +0x5C
    u8 pad60[108 - 96]; // +0x60
    void* f6C; // +0x6C
    void* f70; // +0x70
    void* f74; // +0x74
    void* f78; // +0x78
    void* f7C; // +0x7C
    void* f80; // +0x80
    void* f84; // +0x84
    void* f88; // +0x88
    void* f8C; // +0x8C
    void* f90; // +0x90
    void* f94; // +0x94
    void* f98; // +0x98
    void* f9C; // +0x9C
    void* fA0; // +0xA0
};

extern "C" Obj* fn_1_1E5D38(Obj* p, s16 flag);

extern "C" s32 fn_1_1E5BE8() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(180, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_2A348;
        fn_80007024((char*)p + 28, (void*)fn_1_1E61FC, (void*)fn_1_41280, 4, 4);
        fn_80007024((char*)p + 44, (void*)fn_1_1E61F0, (void*)fn_1_412F4, 4, 4);
        fn_80007024((char*)p + 60, (void*)fn_1_1E61E4, (void*)fn_1_128F8, 4, 4);
        p->f4C = 0;
        p->f54 = 0;
        p->f58 = 0;
        p->f5C = 0;
        p->vt = lbl_1_data_2A430;
        p->f6C = 0;
        p->f70 = 0;
        p->f74 = 0;
        p->f78 = 0;
        p->f7C = 0;
        p->f80 = 0;
        p->f84 = 0;
        p->f88 = 0;
        p->f8C = 0;
        p->f90 = 0;
        p->f94 = 0;
        p->f98 = 0;
        p->f9C = 0;
        p->fA0 = 0;
        fn_80007024((char*)p + 164, (void*)fn_1_1E61D8, (void*)fn_1_1E6164, 4, 4);
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1E5D38(p, 1);
    return r;
}

extern "C" Obj* fn_1_1E5D38(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_1_data_2A430;
        fn_80006FAC((char*)p + 164, (void*)fn_1_1E6164, 4, 4);
        releaseRef((Rt*)p->fA0);
        releaseRef((Rt*)p->f9C);
        releaseRef((Rt*)p->f98);
        releaseRef((Rt*)p->f94);
        releaseRef((Rt*)p->f90);
        releaseRef((Rt*)p->f8C);
        releaseRef((Rt*)p->f88);
        releaseRef((Rt*)p->f84);
        releaseRef((Rt*)p->f80);
        releaseRef((Rt*)p->f7C);
        releaseRef((Rt*)p->f78);
        releaseRef((Rt*)p->f74);
        releaseRef((Rt*)p->f70);
        releaseRef((Rt*)p->f6C);
        p->vt = lbl_1_data_2A348;
        releaseRef((Rt*)p->f5C);
        releaseRef((Rt*)p->f58);
        releaseRef((Rt*)p->f54);
        releaseRef((Rt*)p->f4C);
        fn_80006FAC((char*)p + 60, (void*)fn_1_128F8, 4, 4);
        fn_80006FAC((char*)p + 44, (void*)fn_1_412F4, 4, 4);
        fn_80006FAC((char*)p + 28, (void*)fn_1_41280, 4, 4);
    }
    if (flag > 0)
        __dl__8igObjectFPv(p);
    return p;
}
