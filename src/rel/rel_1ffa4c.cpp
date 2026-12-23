// REL unit .text 0x1FFA4C-0x1FFD84: fn_1_1FFA4C.
// Takes two pooled entries (lists at ctx+0x48 and ctx+0x60), links each into
// the manager's bucket table, runs the bucket hook of the old entries and
// releases both entries. Equivalent C: the retail register flow is not reproduced.

typedef signed int s32;
typedef signed short s16;

#define FLD(p, o) (*(char**)((char*)(p) + (o)))
#define WRD(p, o) (*(s32*)((char*)(p) + (o)))
#define HWD(p, o) (*(s16*)((char*)(p) + (o)))
#define REF_RELEASE(p) \
    do { if (p) { WRD(p, 4) -= 1; if (!(WRD(p, 4) & 0x7FFFFF)) fn_800590E4(p); } } while (0)

extern "C" {
void fn_800282F4(void* array, s32 count, s32 elementSize);
void fn_800590E4(void* p);
void fn_800A66FC(void* p);
void fn_800F7BCC(void* manager, void* entry, s32 index);
void fn_8012AF7C(void* self, void* sub, void* value);
void fn_8012E2EC(void* pool, void* callback);
void fn_80093924(void);
void fn_80094BD8(void);
}

// Takes the next entry of a pool (count +0x14, capacity +0x8, items +0x10), growing it first, and adds a reference.
#define POOL_TAKE(dst, pool, grow)                                  \
    do {                                                            \
        if (WRD(pool, 0x14) >= WRD(pool, 0x8))                      \
            fn_8012E2EC(pool, (void*)(grow));                       \
        s32 i_ = WRD(pool, 0x14);                                   \
        WRD(pool, 0x14) = i_ + 1;                                   \
        dst = FLD(FLD(pool, 0x10), i_ * 4);                         \
        if (dst) WRD(dst, 4) += 1;                                  \
    } while (0)

// Appends item to the bucket of the manager (index = item.+0xA + manager.+0x44[item.+0x8]).
#define BUCKET_ADD(m, item, idx, e)                                 \
    do {                                                            \
        idx = HWD(item, 0xA) + WRD(FLD(m, 0x44), HWD(item, 0x8) * 4); \
        e = FLD(FLD(FLD(m, 0x10), 0x10), idx * 4);                  \
        s32 n_ = WRD(e, 0x8);                                       \
        if (n_ < WRD(e, 0xC)) WRD(e, 0x8) = n_ + 1;                \
        else fn_800282F4(e, n_ + 1, 4);                             \
        *(char**)(FLD(e, 0x10) + n_ * 4) = item;                    \
        fn_800F7BCC(m, e, idx);                                     \
    } while (0)

// Pops the last item of the bucket (after its hook at +0x1C runs with manager.+0x30).
#define BUCKET_REMOVE(m, item, idx, e)                              \
    do {                                                            \
        idx = HWD(item, 0xA) + WRD(FLD(m, 0x44), HWD(item, 0x8) * 4); \
        e = FLD(FLD(FLD(m, 0x10), 0x10), idx * 4);                  \
        s32 n_ = WRD(e, 0x8);                                       \
        void* hook_ = FLD(e, 0x1C);                                 \
        if (hook_)                                                  \
            ((void (*)(void*, s32))hook_)(FLD(FLD(e, 0x10), (n_ - 1) * 4), WRD(m, 0x30)); \
        WRD(e, 0x8) = WRD(e, 0x8) - 1;                              \
        fn_800F7BCC(m, e, idx);                                     \
    } while (0)

extern "C" void fn_1_1FFA4C(char* self, char* ctx) {
    char* m = FLD(ctx, 0x34);
    char* a;
    char* b;
    char* e;
    s32 ia;
    s32 ib;

    POOL_TAKE(a, FLD(ctx, 0x48), fn_80093924);
    POOL_TAKE(b, FLD(ctx, 0x60), fn_80094BD8);
    fn_800A66FC(a + 0xC);
    fn_800A66FC(b + 0xC);
    BUCKET_ADD(m, a, ia, e);
    BUCKET_ADD(m, b, ib, e);
    fn_8012AF7C(FLD(ctx, 0x44), FLD(self, 0x18), m);
    BUCKET_REMOVE(m, b, ib, e);
    BUCKET_REMOVE(m, a, ia, e);
    REF_RELEASE(b);
    REF_RELEASE(a);
}
