// REL unit .text 0x1FC8A4..0x1FCA54: meta field setup (fn_1_1FC8A4) and
// its paired instantiate (fn_1_1FC930, 0x20-byte object). Verified
// against the retail disassembly; shapes as in rel_1df384.cpp and
// rel_1dac78.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores and
// releases; GC/2.7 rematerialises the string-table base in the fields
// function and lays out the instantiate destructor differently.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;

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
void* fn_80056674(void* meta, s32 idx);
void fn_800566BC(void* meta, const char* name, int n);
void fn_80056738(void* meta, const char* a, const char* b, const char* c, s32 idx);
s32 fn_80056B18(void* meta, const char* name);
void fn_8001F2FC(void* field, s32 n);
extern void* lbl_1_bss_5A994;
extern Glob* lbl_802329D0;
extern void* lbl_1_data_2CFE0[];
extern char lbl_1_data_2C8A0[];
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" void fn_1_1FC8A4() {
    void* meta = lbl_1_bss_5A994;
    char* base = lbl_1_data_2C8A0;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x3A8, 1);
    fn_8001F2FC(fn_80056674(meta, idx), 1);
    fn_80056738(meta, base + 0x3B4, base + 0x3B8, base + 0x3BC, idx);
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    u8 pad08[0x14 - 8];
    void* f14; // +0x14
    void* f18; // +0x18
    void* f1C; // +0x1C
};

extern "C" s32 fn_1_1FC930() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x20, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_2CFE0;
        p->f14 = 0;
        p->f18 = 0;
        p->f1C = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_2CFE0;
        releaseRef((Rt*)p->f1C);
        releaseRef((Rt*)p->f18);
        releaseRef((Rt*)p->f14);
        __dl__8igObjectFPv(p);
    }
    return r;
}
