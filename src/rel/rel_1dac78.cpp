// REL unit .text 0x1DAC78..0x1DAEAC: fn_1_1DAC78 instantiates a 0x68-byte
// object (vtable chain lbl_1_data_1E2F8 -> lbl_80219D14 -> lbl_80218990 ->
// lbl_1_data_28378 -> lbl_8021CF58 -> lbl_1_data_282DC, handles cleared at
// +8/+0xC/+0x10/+0x1C), reads the context word at lbl_802329D0+0x390 and
// destroys it through fn_1_1DAD34; fn_1_1DAD34 walks the vtable chain back
// down releasing the RefT members at +0x1C/+0x10/+0xC and the StrDeep at +8
// (through fn_1_19FE2C), then frees the object when its flag is positive.
//
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same allocation, stores
// and teardown order written out by hand; GC/2.7 folds the StrDeep header
// access (the known fold) and lays the destructor tails out differently.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

typedef unsigned char u8;
typedef unsigned short u16;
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
Rt* fn_1_19FE2C(void* h);
void fn_8006BD54(void* block, void* header);
}

struct Glob {
    char pad0[0x390];
    s32 off;
};
extern Glob* lbl_802329D0;
extern void* lbl_1_data_1E2F8[];
extern void* lbl_80219D14[];
extern void* lbl_80218990[];
extern void* lbl_1_data_28378[];
extern void* lbl_8021CF58[];
extern void* lbl_1_data_282DC[];

struct Obj {
    void** vt;     // 0x00
    u32 rc;        // 0x04
    void* s8;      // 0x08 (StrDeep data pointer)
    Rt* rC;        // 0x0C
    Rt* r10;       // 0x10
    u32 pad14[2];  // 0x14
    Rt* r1C;       // 0x1C
};

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" {
void fn_1_1DAD34(Obj* self, s16 flag);

s32 fn_1_1DAC78() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x68, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_1E2F8;
        p->s8 = 0;
        p->vt = lbl_80219D14;
        p->rC = 0;
        p->r10 = 0;
        p->vt = lbl_80218990;
        p->r1C = 0;
        p->vt = lbl_1_data_28378;
        p->vt = lbl_8021CF58;
        p->vt = lbl_1_data_282DC;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1DAD34(p, 1);
    return r;
}

void fn_1_1DAD34(Obj* self, s16 flag) {
    if (self != 0) {
        self->vt = lbl_1_data_282DC;
        self->vt = lbl_8021CF58;
        self->vt = lbl_1_data_28378;
        self->vt = lbl_80218990;
        releaseRef(self->r1C);
        self->vt = lbl_80219D14;
        releaseRef(self->r10);
        releaseRef(self->rC);
        self->vt = lbl_1_data_1E2F8;
        if (self->s8 != 0) {
            Rt* h = fn_1_19FE2C((char*)self + 8);
            u32 n = h->rc - 1;
            h->rc = n;
            if (n == 0) fn_8006BD54(h->vt, h);
        }
    }
    if (flag > 0)
        __dl__8igObjectFPv(self);
}
}
