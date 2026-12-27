// Engine unit .text 0x8004FF48..0x80050970: initialises the engine context
// pools and object table (fn_8004FF48).
//
// It reads the pool settings from the configuration source of the global
// context (lbl_802329D0), creates the system pool (arena or malloc, from
// lbl_802329E4), installs it in the context, then fills the 0x27 object slots:
// each slot takes its object from the pool named by "<slot>PoolClass" or is
// created from the pool selected by "<slot>PoolPreSize". Finally it creates
// the driver, scratch and scratch-pad pools and releases the objects that no
// longer answer.
//
// Every call argument below was read from the retail code, one call site at a
// time (the m2c draft leaves them unverified). Vtable slots are called by
// byte offset, as in igMeta_80051FB8.cpp; a slot returning a 64-bit value
// gives it in r3:r4, so `(igU32)` of such a call is the retail `mr rx,r4`.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F8DB8[]; /* string pool, starts at "Default" */
extern void* lbl_801EEC34;
extern igS32 lbl_801EEC38;
extern void* lbl_802328D8;
extern void* lbl_80232948; /* igArenaMemoryPool meta object */
extern char* lbl_802329E4;  /* selected system pool class name */
extern void* lbl_80233420;  /* igMallocMemoryPool meta object */
extern void* lbl_802334E0;
extern void* lbl_802334E4;
extern void* lbl_80233B78;
extern char __vt__igArenaMemoryPool[];
extern char __vt__igMallocMemoryPool[];

void* fn_8004E088(igU32 size, igS32 zero, void* pool);
void fn_800525D4(void* object);
void fn_8004E1FC(void* pool);
igU32 fn_8004E148();
void fn_8004E158(void* pool);
void* fn_8001C414(igS32 index);
void* fn_8001C9A4();
void* fn_8001C948();
void* fn_8001C8EC();
void* fn_80056AE8(const char* name);
void fn_800590E4(igObject* object);
void fn_8006BD54(void* block, void* header);
void fn_80062D70(void* config, igS32 mode, const char* name, void* value,
                 void* out, igS32 def, igS32 flags);
void fn_80062CBC(void* config, igS32 mode, const char* name, void* value,
                 void* out, void* def, igS32 flags);
void fn_80062054(void* config, igS32 mode, const char* name, void* out,
                 void* def, igS32 flags);
void fn_800622D8(void* config, igS32 mode, const char* name, void* out,
                 const char* errName, igS32 flags);
igU8 fn_8005A5AC(void* object, void* meta);
void fn_8005E220(const char* format, ...);
void fn_8005E4F8();
char* fn_800561D8(void* meta, void* pool);
int strcmp(const char* a, const char* b);
int sprintf(char* buffer, const char* format, ...);
}

#define SLOT(object, offset) (((void**)*(void**)(object))[(offset) / 4])

/* The object slots of the engine context: vtable, refcount, then fields the
 * statistic printers and this initialiser read. */
struct PoolView {
    void* vtable;              // +0x00
    igU32 refCount;            // +0x04
    igU8 _08[0x40 - 0x08];
    void* _40;                 // +0x40
    igU8 _44[0x70 - 0x44];
    igU32 _70;                 // +0x70
};

/* The manager's own table: vtable and the 0x27 object pointers at +4. */
struct ManagerView {
    void* vtable;              // +0x00
    void* objects[0x27];       // +0x04
};

typedef void* (*GetObjectFn)(void* self, igS32 index);
typedef char* (*GetNameFn)(void* self, igS32 index);
typedef void (*SetObjectFn)(void* self, igS32 index, void* value);
typedef void (*SetObjectCtxFn)(void* self, igS32 index, void* value,
                              igContext* context);
typedef void (*SlotVoidFn)(void* self);
typedef igU32 (*SlotU32Fn)(void* self);
typedef igU8 (*SlotU8Fn)(void* self);
typedef void* (*SlotPtrFn)(void* self, igS32 a, igS32 b);
typedef void (*SlotResult1Fn)(void* out, void* self);
typedef void (*SlotResult2Fn)(void* out, void* self, igS32 value);
typedef void (*SlotAllocFn)(void* out, void* self, void* memory, igU64 size,
                            igU32 flag);

extern "C" void fn_8004FF48(void* self) {
    igContext* ctx = lbl_802329D0;
    ManagerView* manager = (ManagerView*)self;
    char* names = lbl_801F8DB8;
    PoolView* oldPool = (PoolView*)ctx->_30;
    PoolView* currentPool = (PoolView*)ctx->_34;
    PoolView* pool = oldPool;
    PoolView* mainPool = oldPool;
    igS32 oldValue = lbl_801EEC38;
    void* sp48 = 0;   /* string returned by the config parser */
    igS32 sp44 = oldValue;
    void* sp40 = lbl_801EEC34;
    void* sp3C = lbl_802328D8;
    igS32 sp38 = 0;
    igS32 sp34 = 0;
    igS32 sp2C = 0;
    igS32 sp4C = 0;
    igS32 sp28 = 0;
    igS32 sp30 = 0;
    char buffer[0x100];

    fn_80062D70(ctx->_38, 2, names + 0x210, fn_8001C9A4(), &sp44, oldValue, 0);
    fn_80062CBC(ctx->_38, 2, names + 0x234, fn_8001C948(), &sp40, lbl_801EEC34, 0);
    fn_80062CBC(ctx->_38, 2, names + 0x258, fn_8001C8EC(), &sp3C, lbl_802328D8, 0);
    lbl_801EEC38 = sp44;
    lbl_801EEC34 = sp40;
    lbl_802328D8 = sp3C;
    if (fn_8005A5AC(oldPool, lbl_80232948))
        oldPool->_70 = (oldPool->_70 & 1u) | (sp44 & ~1u);

    fn_80062054(ctx->_38, 2, names + 0x288, &sp34, 0, 0);
    if (sp34 > 0) {
        if (lbl_802329E4 != 0) {
            if (strcmp(lbl_802329E4, names + 0x1E8) == 0) {
                pool = (PoolView*)fn_8004E088(0x90, 0, lbl_802334E4);
                if (pool != 0) {
                    fn_800525D4(pool);
                    pool->vtable = __vt__igArenaMemoryPool;
                    *(void**)((char*)pool + 0x10) = 0;
                    *(void**)((char*)pool + 0x60) = 0;
                }
            } else if (strcmp(lbl_802329E4, names + 0x1FC) == 0) {
                pool = (PoolView*)fn_8004E088(0x68, 0, lbl_802334E4);
                if (pool != 0) {
                    fn_800525D4(pool);
                    pool->vtable = __vt__igMallocMemoryPool;
                    *(void**)((char*)pool + 0x0C) = 0;
                    *(void**)((char*)pool + 0x44) = 0;
                }
            } else {
                pool = (PoolView*)fn_8004E088(0x90, 0, lbl_802334E4);
                if (pool != 0) {
                    fn_800525D4(pool);
                    pool->vtable = __vt__igArenaMemoryPool;
                    *(void**)((char*)pool + 0x10) = 0;
                    *(void**)((char*)pool + 0x60) = 0;
                }
            }
        } else {
            pool = (PoolView*)fn_8004E088(0x90, 0, lbl_802334E4);
            if (pool != 0) {
                fn_800525D4(pool);
                pool->vtable = __vt__igArenaMemoryPool;
                *(void**)((char*)pool + 0x10) = 0;
                *(void**)((char*)pool + 0x60) = 0;
            }
        }
        ((SlotVoidFn)SLOT(pool, 0x13C))(pool);
        fn_8004E1FC(pool);
        ((SlotVoidFn)SLOT(pool, 0x6C))(pool);
        mainPool = pool;
        ctx->_30 = pool;
        currentPool = (PoolView*)ctx->_34;
        ctx->_5C = 1;
        if (fn_8005A5AC(currentPool, lbl_80232948)) {
            igU32 result;
            ((SlotResult2Fn)SLOT(currentPool, 0x144))(&result, currentPool,
                                                     sp34);
        }
        ((SetObjectFn)SLOT(self, 0x10))(self, 0, ctx->_30);
        ((SetObjectFn)SLOT(self, 0x10))(self, 3, ctx->_34);
        ((SetObjectFn)SLOT(self, 0x10))(self, 1, ctx->_34);
    }

    if (fn_8005A5AC(mainPool, lbl_80232948)) {
        fn_80062054(ctx->_38, 2, names + 0x29C, &sp38, 0, 0);
        if (sp38 > 0) {
            igU32 result;
            ((SlotResult2Fn)SLOT(mainPool, 0x144))(&result, mainPool, sp38);
        }
    }

    if (fn_8004E148() == 0) {
        PoolView* extra = (PoolView*)fn_8001C414(0);
        if (fn_8005A5AC(extra, lbl_80232948)) {
            fn_80062054(ctx->_38, 2, names + 0x2B0, &sp2C, 0, 0);
            if (sp2C > 0) {
                igU32 result;
                ((SlotResult2Fn)SLOT(extra, 0x144))(&result, extra, sp2C);
            }
        }
        ((SlotVoidFn)SLOT(extra, 0x6C))(extra);
        fn_8004E158(extra);
        ((SetObjectFn)SLOT(self, 0x10))(self, 2, extra);
    }

    ((SlotVoidFn)SLOT(self, 0x38))(self);
    for (igS32 i = 0; i < 0x27; i++) {
        if (i == 0x12)
            continue;
        void* entry = manager->objects[i];
        void* object;
        if (entry == 0) {
            sprintf(buffer, names + 0x2C8,
                    ((GetNameFn)SLOT(self, 0x14))(self, i));
            fn_800622D8(ctx->_38, 2, buffer, &sp48, names + 0x1E4, 0);
            void* meta = 0;
            if (sp48 != 0 && *(char*)sp48 != 0) {
                meta = fn_80056AE8((const char*)sp48);
                if (meta == 0)
                    meta = lbl_80232948;
            }
            object = meta != 0 ? fn_800561D8(meta, pool) : 0;
        } else {
            object = entry;
        }
        sprintf(buffer, names + 0x2D4,
                ((GetNameFn)SLOT(self, 0x14))(self, i));
        fn_80062054(ctx->_38, 2, buffer, &sp4C, 0, 0);
        if (sp4C != 0) {
            if (object == 0) {
                void* meta;
                if (lbl_802329E4 != 0) {
                    meta = fn_80056AE8(lbl_802329E4);
                    if (meta == 0)
                        meta = lbl_80232948;
                } else {
                    meta = lbl_80232948;
                }
                if (meta != 0)
                    object = fn_800561D8(meta, pool);
            }
            if (object != 0 && fn_8005A5AC(object, lbl_80232948) &&
                ((SlotU32Fn)SLOT(object, 0x148))(object) == 0) {
                igU32 result;
                ((SlotResult2Fn)SLOT(object, 0x144))(&result, object, sp4C);
            }
        }
        if (object == 0)
            object = mainPool;
        if (object != entry) {
            ((SetObjectFn)SLOT(self, 0x10))(self, i, object);
            if (object != mainPool && object != currentPool) {
                PoolView* view = (PoolView*)object;
                view->refCount--;
                if ((view->refCount & 0x7FFFFF) == 0)
                    fn_800590E4((igObject*)object);
            }
        }
    }

    fn_80062054(ctx->_38, 2, names + 0x2E4, &sp28, 0, 0);
    PoolView* driver = (PoolView*)manager->objects[0xF];
    if (sp28 != 0) {
        if (driver == mainPool)
            driver = (PoolView*)fn_8001C414(0);
        igU32 result;
        ((SlotResult2Fn)SLOT(driver, 0x144))(&result, driver, sp28);
        ((SetObjectFn)SLOT(self, 0x10))(self, 0xF, driver);
        ctx->_58 = driver;
    }
    fn_80062054(ctx->_38, 2, names + 0x2F4, &sp30, 0, 0);
    fn_80062054(ctx->_38, 2, names + 0x304, &sp30, (void*)sp30, 0);
    if (sp30 != 0) {
        PoolView* scratch = (PoolView*)fn_8001C414(0);
        igU32 mask = ((SlotU32Fn)SLOT(lbl_80233B78, 0x38))(lbl_80233B78) - 1;
        igU32 aligned = (sp30 + (((SlotU32Fn)SLOT(lbl_80233B78, 0x38))(
                                    lbl_80233B78) -
                                1)) &
                        ~mask;
        sp30 = aligned;
        void* memory = ((SlotPtrFn)SLOT(lbl_80233B78, 0x28))(lbl_80233B78, 0,
                                                            aligned);
        if (memory != 0) {
            igU32 result;
            ((SlotAllocFn)SLOT(scratch, 0x54))(&result, scratch, memory,
                                              (igU64)(igS32)aligned, 0);
        }
        ctx->_60 = scratch;
        ((SetObjectCtxFn)SLOT(self, 0x10))(self, 0x12, scratch, ctx);
    }

    ((SlotVoidFn)SLOT(self, 0x3C))(self);
    for (igS32 i = 0; i < 0x27; i++) {
        void* object = ((GetObjectFn)SLOT(self, 0x08))(self, i);
        if (object != 0 && ((SlotU8Fn)SLOT(object, 0x78))(object) == 0)
            ((SlotVoidFn)SLOT(object, 0x6C))(object);
    }
    lbl_802334E0 = mainPool;
    lbl_802334E4 = mainPool;
    if (lbl_801EEC38 & 8) {
        igU32 result;
        ((SlotResult2Fn)SLOT(mainPool, 0x7C))(&result, mainPool, 1);
        if (currentPool != mainPool)
            ((SlotResult2Fn)SLOT(currentPool, 0x7C))(&result, currentPool, 1);
    }
    if (sp48 != 0) {
        igStringHeader* header = (igStringHeader*)((char*)sp48 - 8);
        if (--header->count == 0)
            fn_8006BD54(header->block, header);
    }
}
