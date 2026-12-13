// REL unit .text 0x20BDD4..0x20C4B4: hash-bucket append/remove
// dispatch (fn_1_20BDD4), holder creation (fn_1_20C1FC), global
// releases (fn_1_20C344), the byte-gate callback (fn_1_20C3D8) and
// its registration (fn_1_20C418). Verified against the retail
// disassembly (fn_800F7BCC takes ctx/list/index in r3/r4/r5 per its
// DOL body; the extra caller registers are ignored by the callee).
// EQUIVALENT, not matching (docs/EQUIVALENT.md): same calls, stores
// and arguments; GC/2.7 register allocation/scheduling differs.

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned long u32;
typedef signed long s32;
typedef signed short s16;

struct Rt { void** vt; u32 rc; };

struct Holder {
    void** vt;        // +0x00
    u32 rc;           // +0x04
    s16 f8;           // +0x08
    s16 fA;           // +0x0A
};

struct List {
    void** vt;        // +0x00
    u32 rc;           // +0x04 (count lives at +8 in the bucket lists)
    s32 count8;       // +0x08
    s32 capC;         // +0x0C
    void** items10;   // +0x10
    u8 pad14[0x1C - 0x14];
    void* f1C;        // +0x1C (callback slot)
};

struct Ctx {
    u8 pad00[0x10];
    List* f10Holder;  // +0x10 (object holding the bucket array at +0x10)
    u8 pad14[0x30 - 0x14];
    s32 f30;          // +0x30
    u8 pad34[0x44 - 0x34];
    s32* arr44;       // +0x44
};

struct BucketHolder {
    void** items10;   // +0x00 (bucket array base stored inline)
};

struct ArgBDD4 {
    u8 pad00[0x34];
    Ctx* f34;         // +0x34
};

struct ArgBDD4_1 {
    u8 pad00[0x3C];
    Holder* f3C;      // +0x3C
};

struct MetaHolder {
    u8 pad00[0x24];
    u32 f24;          // +0x24
};

struct PoolCA40 {
    u8 pad000[0x334];
    Rt* f334;         // +0x334
    u8 pad338[0x344 - 0x338];
    Rt* f344;         // +0x344
    u8 pad348[0x354 - 0x348];
    Rt* f354;         // +0x354
};

struct Vt58 {
    u8 pad000[0x58];
    void (*slot58)(void* self, s16 a);   // +0x58
};

struct Vt74 {
    u8 pad000[0x74];
    void (*slot74)(void* self, s32 a);   // +0x74
};

extern "C" {
void fn_800590E4(void* p);
void fn_800282F4(void* vec, s32 n, s32 elem);
void fn_800F7BCC(void* ctx, void* list, s32 idx);
void* fn_8004E1C0();
void* fn_80100948(void* pool);
void fn_801361BC(void* self, void* meta, void* fn, void* slot);
s32 fn_801362B8(void* a, void* b);
s32 fn_80100264(void* a, void* b);
Rt* fn_80086BA8(void* pool);
Rt* fn_80089F80(void* pool);
Rt* fn_8009ACD8(void* pool);
void fn_1_20A614();
extern u8 lbl_1_data_2EAD8;
extern void* lbl_1_bss_5C9F0;
extern PoolCA40 lbl_1_bss_5CA40;
extern Rt* lbl_1_bss_5CD74;
extern Rt* lbl_1_bss_5CD84;
}

static inline void releaseRef(Rt* o) {
    if (o) {
        o->rc = o->rc - 1;
        if ((o->rc & 0x7FFFFF) == 0) fn_800590E4(o);
    }
}

static inline void appendToList(List* list, void* item) {
    s32 n = list->count8;
    if (n < list->capC)
        list->count8 = n + 1;
    else
        fn_800282F4(list, n + 1, 4);
    list->items10[n] = item;
}

static inline s32 bucketIndex(Ctx* ctx, Holder* h) {
    return h->fA + ctx->arr44[h->f8];
}

static inline List* bucketList(Ctx* ctx, s32 idx) {
    void** arr = *(void***)((char*)ctx->f10Holder + 0x10);
    return (List*)arr[idx];
}

extern "C" s32 fn_1_20BDD4(ArgBDD4* arg0, ArgBDD4_1* arg1) {
    Holder* h4 = arg1->f3C;
    if (lbl_1_data_2EAD8 != 0)
        return fn_80100264(arg0, arg1);
    Ctx* ctx = arg0->f34;
    Holder* holders[4];
    holders[0] = (Holder*)lbl_1_bss_5CA40.f334;
    holders[1] = (Holder*)lbl_1_bss_5CA40.f344;
    holders[2] = (Holder*)lbl_1_bss_5CA40.f354;
    holders[3] = h4;
    for (int i = 0; i < 4; i++) {
        Holder* h = holders[i];
        s32 idx = bucketIndex(ctx, h);
        List* list = bucketList(ctx, idx);
        appendToList(list, h);
        fn_800F7BCC(ctx, list, idx);
    }
    s32 result = fn_801362B8(arg0, arg1);
    Holder* removers[4];
    removers[0] = h4;
    removers[1] = (Holder*)lbl_1_bss_5CA40.f344;
    removers[2] = (Holder*)lbl_1_bss_5CA40.f354;
    removers[3] = (Holder*)lbl_1_bss_5CA40.f334;
    for (int i = 0; i < 4; i++) {
        Holder* h = removers[i];
        s32 idx = bucketIndex(ctx, h);
        List* list = bucketList(ctx, idx);
        void (*cb)(void*, s32) = (void (*)(void*, s32))list->f1C;
        if (cb != 0)
            cb(list->items10[list->count8 - 1], ctx->f30);
        list->count8 = list->count8 - 1;
        fn_800F7BCC(ctx, list, idx);
    }
    return result;
}

extern "C" void fn_1_20C1FC() {
    void* pool = fn_8004E1C0();
    releaseRef(lbl_1_bss_5CA40.f334);
    lbl_1_bss_5CA40.f334 = fn_8009ACD8(pool);
    ((Vt74*)lbl_1_bss_5CA40.f334->vt)->slot74(lbl_1_bss_5CA40.f334, 1);
    ((Vt58*)lbl_1_bss_5CA40.f334->vt)->slot58(lbl_1_bss_5CA40.f334, 0);
    pool = fn_8004E1C0();
    releaseRef(lbl_1_bss_5CA40.f344);
    lbl_1_bss_5CA40.f344 = fn_80089F80(pool);
    ((Vt74*)lbl_1_bss_5CA40.f344->vt)->slot74(lbl_1_bss_5CA40.f344, 0);
    pool = fn_8004E1C0();
    releaseRef(lbl_1_bss_5CA40.f354);
    lbl_1_bss_5CA40.f354 = fn_80086BA8(pool);
    ((Vt74*)lbl_1_bss_5CA40.f354->vt)->slot74(lbl_1_bss_5CA40.f354, 0);
}

extern "C" void fn_1_20C344() {
    releaseRef(lbl_1_bss_5CD74);
    lbl_1_bss_5CD74 = 0;
    releaseRef(lbl_1_bss_5CD84);
    lbl_1_bss_5CD84 = 0;
}

extern "C" void fn_1_20C3D8(void* arg0, void* arg1) {
    u8 saved = lbl_1_data_2EAD8;
    lbl_1_data_2EAD8 = 0;
    fn_801362B8(arg0, arg1);
    lbl_1_data_2EAD8 = saved;
}

extern "C" void fn_1_20C418() {
    Rt* sp8 = (Rt*)fn_80100948(fn_8004E1C0());
    if (lbl_1_bss_5C9F0 == 0 || (((MetaHolder*)lbl_1_bss_5C9F0)->f24 & 4) == 0)
        fn_1_20A614();
    fn_801361BC(sp8, lbl_1_bss_5C9F0, (void*)fn_1_20C3D8, &lbl_1_bss_5C9F0);
    releaseRef(sp8);
}
