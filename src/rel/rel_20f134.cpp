// REL unit .text 0x20F134..0x20F33C: meta field setup (fn_1_20F134) and
// its paired instantiate (fn_1_20F27C, 0x18-byte object). Verified
// against the retail disassembly; shapes as in rel_1df384.cpp and
// rel_1dac78.cpp.
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores and
// releases; GC/2.7 rematerialises the string-table base in the fields
// function and lays out the instantiate destructor differently.

typedef unsigned char u8;
typedef unsigned long u32;
typedef signed long s32;
typedef float f32;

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
void* fn_800575B0(void* p);
void fn_8003A1D4(void* field, f32 value);
extern void* lbl_1_bss_5D394;
extern void* lbl_1_bss_5D398;
extern Glob* lbl_802329D0;
extern void* lbl_1_data_30454[];
extern f32 lbl_1_rodata_176E0;
extern char lbl_1_data_2F010[];
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

extern "C" void fn_1_20F134() {
    void* meta = lbl_1_bss_5D398;
    char* base = lbl_1_data_2F010;
    s32 idx = fn_80056B18(meta, base);
    fn_800566BC(meta, base + 0x34, 6);
    u8* f0 = (u8*)fn_80056674(meta, idx);
    if (lbl_1_bss_5D398 == 0)
        lbl_1_bss_5D398 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f0 + 0x38) = lbl_1_bss_5D398;
    u8* f1 = (u8*)fn_80056674(meta, idx + 1);
    if (lbl_1_bss_5D394 == 0)
        lbl_1_bss_5D394 = fn_800575B0(lbl_802329D0->at34);
    *(void**)(f1 + 0x38) = lbl_1_bss_5D394;
    *(u8*)(f1 + 0x34) = 1;
    fn_8003A1D4(fn_80056674(meta, idx + 2), lbl_1_rodata_176E0);
    fn_8003A1D4(fn_80056674(meta, idx + 3), lbl_1_rodata_176E0);
    fn_80056738(meta, base + 0x94, base + 0xAC, base + 0xC4, idx);
}

struct Obj {
    void** vt; // +0x00
    u32 rc;    // +0x04
    void* f8;  // +0x08
    void* fC;  // +0x0C
};

extern "C" s32 fn_1_20F27C() {
    Obj* p = (Obj*)__nw__8igObjectFUlP12igMemoryPool(0x18, 0);
    if (p != 0) {
        __ct__8igObjectFv(p);
        p->vt = lbl_1_data_30454;
        p->f8 = 0;
        p->fC = 0;
    }
    s32 r = *(s32*)((char*)p + lbl_802329D0->off);
    if (p != 0) {
        p->vt = lbl_1_data_30454;
        releaseRef((Rt*)p->f8);
        __dl__8igObjectFPv(p);
    }
    return r;
}
