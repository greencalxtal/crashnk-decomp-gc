// REL unit .text 0x1EA03C (fn_1_1EA03C): instantiate via igObject pool allocation.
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
void fn_8006BD54(void* block, void* header);
void fn_80007024(void* ptr, void* ctor, void* dtor, int size, int count);
void fn_80006FAC(void* ptr, void* fn, int a, int b);
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_1_data_240CC[];
extern void* lbl_1_data_2B18C[];
void fn_1_1EA2F8();
void fn_1_E42A4();
void fn_1_1DAC08();
void fn_1_1EA2EC();
void fn_1_19D720();
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8; // +0x8
    u8 padC[584 - 12]; // +0xC
    void* f248; // +0x248
    void* f24C; // +0x24C
    void* f250; // +0x250
    void* f254; // +0x254
};

extern "C" s32 fn_1_1EA03C() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(616, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->f8 = 0;
        p->vt = lbl_1_data_240CC;
        p->vt = lbl_1_data_2B18C;
        fn_80007024((char*)p + 20, (void*)fn_1_1EA2F8, (void*)fn_1_E42A4, 4, 4);
        fn_80007024((char*)p + 36, (void*)fn_1_1DAC08, 0, 64, 4);
        fn_80007024((char*)p + 292, (void*)fn_1_1DAC08, 0, 64, 4);
        fn_80007024((char*)p + 548, (void*)fn_1_1EA2EC, (void*)fn_1_19D720, 4, 4);
        fn_80007024((char*)p + 564, (void*)fn_1_1EA2EC, (void*)fn_1_19D720, 4, 4);
        p->f248 = 0;
        p->f24C = 0;
        p->f250 = 0;
        p->f254 = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2B18C;
        if (p->f254) {
            Rt* h = (Rt*)((char*)p->f254 - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
        if (p->f250) {
            Rt* h = (Rt*)((char*)p->f250 - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
        if (p->f24C) {
            Rt* h = (Rt*)((char*)p->f24C - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
        if (p->f248) {
            Rt* h = (Rt*)((char*)p->f248 - 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
        fn_80006FAC((char*)p + 564, (void*)fn_1_19D720, 4, 4);
        fn_80006FAC((char*)p + 548, (void*)fn_1_19D720, 4, 4);
        fn_80006FAC((char*)p + 20, (void*)fn_1_E42A4, 4, 4);
        p->vt = lbl_1_data_240CC;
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
