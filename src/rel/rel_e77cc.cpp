// REL unit .text 0xE77CC..0xE7B80 (HUD: teardown and reload of the per-screen HUD tables).
//
// Drops the two text readers (Hud+0x4, +0x8), resolves 26 keys and 20x3 optional
// keys through fn_1_135B20 into the Hud tables, builds the HUD resource pool
// entries, then calls each child and rebuilds the slot list. The string pools
// come from the cache at lbl_802333A8; the 26 key names are a rodata table.
// Equivalent: the retail 26-key copy into a stack buffer is read straight from
// rodata (same values); the dead "addic." pointer tests are dropped.

typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct Child;
struct Obj;
struct Hud;

struct ObjVT {
    u8 pad00[0x2C];
    void (*slot2c)(Obj* self, void* reader);                // 0x2C
};

struct Obj {
    const ObjVT* vt;                                        // 0x00
};

struct ChildVT {
    u8 pad00[0x18];
    void (*slot18)(Child* self);                            // 0x18
};

struct Child {
    u8 pad00[4];
    const ChildVT* vt;                                      // 0x04
};

struct Rt;

struct RtVT {
    u8 pad00[0x78];
    void (*slot78)(Rt* self, void* arg);                    // 0x78
};

struct Rt {
    const RtVT* vt;                                         // 0x00
    u32 refcnt;                                             // 0x04
};

struct Mgr338 {
    u8 pad00[0xC];
    void* v0c;                                              // 0x0C
};

struct BObj {
    u8 pad00[8];
    void* p8;                                               // 0x08
};

struct Pool554 {
    u8 pad00[0x20];
    void* list20;                                           // 0x20
};

struct Hud {
    u8 pad00[4];
    void* p4;                                               // 0x04 first reader
    void* p8;                                               // 0x08 second reader
    u8 flagC;                                               // 0x0C
    u8 pad0d[7];
    Child* child[200];                                      // 0x14
    s32 childCount;                                         // 0x334
    Mgr338* m338;                                           // 0x338
    void* tbl33c[26];                                       // 0x33C
    void* rows[20][3];                                      // 0x3A4
    u8 pad494[4];
    BObj* mB;                                               // 0x498
    u8 pad49c[8];
    s32 slotCount;                                          // 0x4A4
    u8 pad4a8[0x554 - 0x4A8];
    Pool554* m554;                                          // 0x554
};

struct G28B0 {
    u8 pad00[0x180];
    s32 g180;                                               // 0x180
    s32 g184;                                               // 0x184
};

struct G730 {
    u8 pad00[0x70];
    void* p70;                                              // 0x70
    u8 pad74[0xA70 - 0x74];
    s32 a70;                                                // 0xA70
};

struct Count154 {
    u8 pad00[0x154];
    s32 n154;                                               // 0x154
};

struct Screen4604 {
    u8 pad00[8];
    void** p8;                                              // 0x08
};

extern "C" {
void fn_1_179630(void* reader, s32 flags);
void fn_1_E8644(Hud* self, s32 index);
void* fn_1_135B20(void* table, const char* key);
u32 fn_80046988(s32 size);
void* fn_8004679C(void* memory);
void* fn_800468DC(void* pool, const char* text);
Rt* fn_80098284(void* pool);
void fn_8005B9F8(void* list, void* value);
void fn_800590E4(void* p);
void fn_8006BD54(void* block, void* chunk);
void fn_80166BCC(void* a, void* b, void* c);
void fn_80166B24(void* a, void* b);
extern const char* const lbl_1_rodata_15908[26];
extern char lbl_1_data_127D0[];
extern G28B0* lbl_1_bss_28B0;
extern G730* lbl_1_bss_730;
extern Count154* lbl_1_bss_B834;
extern Screen4604* lbl_1_bss_4604;
extern void* lbl_802333A8;
}

// Drops a reader: fn_1_179630(reader, -1), then the object's slot 0x2C.
static void dropReader(void* r) {
    fn_1_179630(r, -1);
    Obj* x = *(Obj**)r;
    x->vt->slot2c(x, r);
}

// Lookup in the shared string pool; the pool is created on first use.
static void* poolLookup(const char* text) {
    if (lbl_802333A8 == 0) {
        void* m = (void*)fn_80046988(0x10);
        if (m != 0) {
            m = fn_8004679C(m);
        }
        lbl_802333A8 = m;
    }
    return fn_800468DC(lbl_802333A8, text);
}

// Releases one reference of a counted block: count at p-4, owner pointer at p-8.
static void releaseBlock(void* p) {
    if (p == 0) {
        return;
    }
    u32* count = (u32*)((char*)p - 4);
    *count -= 1;
    if (*count == 0) {
        fn_8006BD54(*(void**)((char*)p - 8), (char*)p - 8);
    }
}

extern "C" void fn_1_E77CC(Hud* h) {
    if (h->p4 != 0) {
        dropReader(h->p4);
        h->p4 = 0;
    }
    if (h->p8 != 0) {
        dropReader(h->p8);
        h->p8 = 0;
    }

    for (s32 i = 0; i < 26; i++) {
        h->tbl33c[i] = fn_1_135B20(h->m338, lbl_1_rodata_15908[i]);
    }

    if (lbl_1_bss_28B0->g180 != 0 || lbl_1_bss_28B0->g184 != 0) {
        const char* const* names = (const char* const*)(lbl_1_data_127D0 + 0x7B4);
        for (s32 k = 0; k < 20; k++) {
            for (s32 j = 0; j < 3; j++) {
                const char* p = names[k * 3 + j];
                if (p != 0 && *p != 0) {
                    h->rows[k][j] = fn_1_135B20(h->m338, p);
                }
            }
        }
    }

    Rt* rt = fn_80098284(lbl_1_bss_730->p70);
    rt->vt->slot78(rt, h->m338->v0c);
    fn_8005B9F8(h->m554->list20, rt);
    if (rt != 0) {
        rt->refcnt -= 1;
        if ((rt->refcnt & 0x7FFFFF) == 0) {
            fn_800590E4(rt);
        }
    }

    for (s32 i = 0; i < h->childCount; i++) {
        Child* c = h->child[i];
        c->vt->slot18(c);
    }

    void** screen8 = lbl_1_bss_4604->p8;
    void* x = screen8[0];
    void* sp0C = poolLookup(lbl_1_data_127D0 + 0x8AC);
    void* sp08 = poolLookup(lbl_1_data_127D0 + 0x8B4);
    BObj* b = h->mB;
    fn_80166BCC(x, sp0C, b->p8);
    fn_80166BCC(x, b->p8, sp08);
    fn_80166B24(x, b->p8);

    h->slotCount = 0;
    for (s32 i = 0; i < lbl_1_bss_B834->n154; i++) {
        fn_1_E8644(h, i);
    }

    h->flagC = 1;
    releaseBlock(sp08);
    releaseBlock(sp0C);
}
