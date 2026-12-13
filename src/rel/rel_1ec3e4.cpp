// REL unit .text 0x1EC3E4..0x1ECCF0: one-field meta setup, a 0x238-byte
// instantiate, its three-level deleting-destructor chain
// (fn_1_1EC4C0 -> fn_1_1EC584 -> fn_1_1EC648, each calling the next with
// flag 0 and freeing only when its own flag is positive) and the matching
// two-level constructor chain (fn_1_1ECBDC base constructor with the
// fn_800A66FC sub-object initializers, then fn_1_1ECB94). Call arguments
// and member offsets were verified against the retail disassembly.
// Type and member names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same allocation, stores,
// releases and calls; GC/2.7 lays the nested destructor checks out
// differently from retail's class-destructor chain (and rematerialises
// the fields-init string-table base in the fields functions).

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Rt {
    void** vt;
    u32 rc;
};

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
void fn_800A66FC(void* m);
s32 fn_80056B18(void* meta, const char* name);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
extern Glob* lbl_802329D0;
extern void* lbl_1_bss_58F4C;
extern char lbl_1_data_2A5F0[];
extern void* lbl_1_data_2B4A8[];
extern void* lbl_80218264[];
extern void* lbl_80216578[];
extern void* lbl_8021DCA8[];
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

struct Obj {
    void** vt;      // +0x00
    u32 rc;         // +0x04
    u8 pad08[0x1C - 8];
    void* f1C;      // +0x1C
    void* f20;      // +0x20
    void* f24;      // +0x24
    u8 pad28[0x34 - 0x28];
    void* f34;      // +0x34
    void* f38;      // +0x38
    void* f3C;      // +0x3C
    void* f40;      // +0x40
    void* f44;      // +0x44
    void* f48;      // +0x48
    void* f4C;      // +0x4C
    void* f50;      // +0x50
    void* f54;      // +0x54
    void* f58;      // +0x58
    void* f5C;      // +0x5C
    void* f60;      // +0x60
    u8 pad64[0xE8 - 0x64];
    void* fE8;      // +0xE8
    void* fEC;      // +0xEC
    void* fF0;      // +0xF0
    void* fF4;      // +0xF4
    void* fF8;      // +0xF8
    void* fFC;      // +0xFC
    void* f100;     // +0x100
    void* f104;     // +0x104
    void* f108;     // +0x108
    void* f10C;     // +0x10C
    u8 pad110[0x150 - 0x110];
    void* f150;     // +0x150
    u8 pad154[0x1D8 - 0x154];
    void* f1D8;     // +0x1D8
    u8 pad1DC[0x224 - 0x1DC];
    void* f224;     // +0x224
    u8 pad228[0x230 - 0x228];
    void* f230;     // +0x230
    void* f234;     // +0x234
};

extern "C" Obj* fn_1_1EC648(Obj* p, s16 flag);
extern "C" Obj* fn_1_1EC584(Obj* p, s16 flag);
extern "C" Obj* fn_1_1EC4C0(Obj* p, s16 flag);
extern "C" Obj* fn_1_1ECBDC(Obj* p);
extern "C" Obj* fn_1_1ECB94(Obj* p);

extern "C" void fn_1_1EC3E4() {
    void* meta = lbl_1_bss_58F4C;
    char* base = lbl_1_data_2A5F0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x648, 1);
    fn_80056738(meta, base + 0x658, base + 0x65C, base + 0x660, idx);
}

extern "C" s32 fn_1_1EC45C() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x238, 0);
    if (p != 0)
        p = fn_1_1ECB94(p);
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    fn_1_1EC4C0(p, 1);
    return r;
}

extern "C" Obj* fn_1_1EC4C0(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_1_data_2B4A8;
        releaseRef((Rt*)p->f234);
        releaseRef((Rt*)p->f230);
        fn_1_1EC584(p, 0);
        if (flag > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}

extern "C" Obj* fn_1_1EC584(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_80218264;
        releaseRef((Rt*)p->f224);
        releaseRef((Rt*)p->f1D8);
        fn_1_1EC648(p, 0);
        if (flag > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}

extern "C" Obj* fn_1_1EC648(Obj* p, s16 flag) {
    if (p != 0) {
        p->vt = lbl_80216578;
        releaseRef((Rt*)p->f150);
        releaseRef((Rt*)p->f10C);
        releaseRef((Rt*)p->f108);
        releaseRef((Rt*)p->f104);
        releaseRef((Rt*)p->f100);
        releaseRef((Rt*)p->fFC);
        releaseRef((Rt*)p->fF8);
        releaseRef((Rt*)p->fF4);
        releaseRef((Rt*)p->fF0);
        releaseRef((Rt*)p->fEC);
        releaseRef((Rt*)p->fE8);
        releaseRef((Rt*)p->f60);
        releaseRef((Rt*)p->f5C);
        releaseRef((Rt*)p->f58);
        releaseRef((Rt*)p->f54);
        releaseRef((Rt*)p->f50);
        releaseRef((Rt*)p->f4C);
        releaseRef((Rt*)p->f48);
        releaseRef((Rt*)p->f44);
        releaseRef((Rt*)p->f40);
        releaseRef((Rt*)p->f3C);
        releaseRef((Rt*)p->f38);
        releaseRef((Rt*)p->f34);
        releaseRef((Rt*)p->f24);
        releaseRef((Rt*)p->f20);
        p->vt = lbl_8021DCA8;
        releaseRef((Rt*)p->f1C);
        if (flag > 0)
            __dl__8igObjectFPv(p);
    }
    return p;
}

extern "C" Obj* fn_1_1ECB94(Obj* p) {
    fn_1_1ECBDC(p);
    p->vt = lbl_1_data_2B4A8;
    p->f230 = 0;
    p->f234 = 0;
    return p;
}

extern "C" Obj* fn_1_1ECBDC(Obj* p) {
    __ct__8igObjectFv(p);
    p->vt = lbl_8021DCA8;
    p->f1C = 0;
    p->vt = lbl_80216578;
    p->f20 = 0;
    p->f24 = 0;
    p->f34 = 0;
    p->f38 = 0;
    p->f3C = 0;
    p->f40 = 0;
    p->f44 = 0;
    p->f48 = 0;
    p->f4C = 0;
    p->f50 = 0;
    p->f54 = 0;
    p->f58 = 0;
    p->f5C = 0;
    p->f60 = 0;
    fn_800A66FC((char*)p + 0x64);
    fn_800A66FC((char*)p + 0xA4);
    p->fE8 = 0;
    p->fEC = 0;
    p->fF0 = 0;
    p->fF4 = 0;
    p->fF8 = 0;
    p->fFC = 0;
    p->f100 = 0;
    p->f104 = 0;
    p->f108 = 0;
    p->f10C = 0;
    fn_800A66FC((char*)p + 0x110);
    p->f150 = 0;
    fn_800A66FC((char*)p + 0x158);
    fn_800A66FC((char*)p + 0x198);
    p->vt = lbl_80218264;
    p->f1D8 = 0;
    fn_800A66FC((char*)p + 0x1DC);
    p->f224 = 0;
    return p;
}
