// Engine unit .text 0x8005211C..0x8005247C: prints the statistics of one
// memory pool to the debug output (fn_8005211C).
//
// Arguments (from the retail prologue): r3 = the engine memory-pool manager
// (the object at lbl_802334F8: 0x27 object pointers at +4, 0x27 names at
// +0xA0), r4 = display name (null = "Pool statistics"), r5 = the pool object
// to print.
//
// The function first lists every manager slot that holds the object, then
// prints the object's own counters: one block for an igArenaMemoryPool
// (14 values), one for an igMallocMemoryPool (9 values) and a short one for
// any other pool (3 values). The format strings are the ones at
// lbl_801F8DB8 + 0x70C/0x71C/0x724/0x9A4/0xB3C.
//
// Every vtable slot is called by its byte offset, as in
// igMeta_80051FB8.cpp: several slots of the same table return different
// types (u32 in r3 or u64 in r3:r4), so each call site is cast to the exact
// signature the retail code uses.
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801F8DB8[]; /* string pool, starts at "Default" */
extern void* lbl_80232948;  /* igArenaMemoryPool meta object */
extern void* lbl_80233420;  /* igMallocMemoryPool meta object */
void fn_8005E220(const char* format, ...);
void fn_8005E4F8();
igU8 fn_8005A5AC(void* object, void* meta);
igU32 fn_80019B68(void* object);
igU32 fn_80019B7C(void* object);
}

/* The fields of the pool object this unit reads directly. */
struct PoolObject {
    void* vtable;              // +0x00
    igU32 refCount;            // +0x04
    igU8 _08[0x24 - 0x08];
    igU32 _24;                 // +0x24
    igU32 _28;                 // +0x28
    igU8 _2C[0x3C - 0x2C];
    igU32 _3C;                 // +0x3C
    igU32 _40;                 // +0x40
    igU8 _44[0x60 - 0x44];
    igU32 _60;                 // +0x60
    igU8 _64[0x88 - 0x64];
    igU32 _88;                 // +0x88
};

#define SLOT(object, offset) (((void**)*(void**)(object))[(offset) / 4])

typedef void* (*GetObjectFn)(void* self, igS32 index);
typedef char* (*GetNameFn)(void* self, igS32 index);
typedef void* (*GetMetaFn)(void* self);
typedef igU64 (*GetU64Fn)(void* self);
typedef igU32 (*GetU32Fn)(void* self);
typedef void (*SetValueFn)(void* out, void* self, igU32 value);

extern "C" void fn_8005211C(void* self, const char* name, void* object) {
    PoolObject* pool = (PoolObject*)object;

    if (name == 0)
        name = lbl_801F8DB8 + 0x6FC; /* "Pool statistics" */

    igS32 found = 0;
    for (igS32 i = 0; i < 0x27; i++) {
        if (object == ((GetObjectFn)SLOT(self, 0x08))(self, i)) {
            void* meta = ((GetMetaFn)SLOT(object, 0x4C))(object);
            fn_8005E220(lbl_801F8DB8 + 0x70C, name,
                        ((GetNameFn)SLOT(self, 0x14))(self, i),
                        *(char**)((char*)meta + 0x1C));
            fn_8005E4F8();
            found++;
        }
    }
    if (found == 0) {
        fn_8005E220(lbl_801F8DB8 + 0x71C, name);
        fn_8005E4F8();
    }

    if (fn_8005A5AC(object, lbl_80232948)) {
        /* igArenaMemoryPool: the arena block prints 14 values. */
        igU32 arenaCountHigh = fn_80019B7C(object);
        igU32 arenaCount = fn_80019B68(object);
        igU32 highest = ((GetU32Fn)SLOT(object, 0x178))(object);
        igU32 lowest = ((GetU32Fn)SLOT(object, 0x174))(object);
        igU32 preSize = ((GetU32Fn)SLOT(object, 0x148))(object);
        igU32 maxSize = (igU32)((GetU64Fn)SLOT(object, 0x9C))(object);
        igU32 overheadHigh = (igU32)((GetU64Fn)SLOT(object, 0x150))(object);
        igU32 allocHigh = (igU32)((GetU64Fn)SLOT(object, 0x14C))(object);
        igU32 overhead = (igU32)((GetU64Fn)SLOT(object, 0xA8))(object);
        igU32 allocated = (igU32)((GetU64Fn)SLOT(object, 0xA4))(object);
        fn_8005E220(
            lbl_801F8DB8 + 0x724,
            allocated,
            overhead,
            allocHigh,
            overheadHigh,
            pool->_3C,
            pool->_40,
            pool->_3C - pool->_40,
            pool->_88,
            maxSize,
            preSize,
            lowest,
            highest,
            arenaCount,
            arenaCountHigh);
        fn_8005E4F8();
        return;
    }
    if (fn_8005A5AC(object, lbl_80233420)) {
        /* igMallocMemoryPool: 9 values. */
        igU32 freeCount = pool->_28;
        igU32 allocCount = pool->_24;
        igU32 peak = pool->_60;
        igU32 net = allocCount - freeCount;
        igU32 maxSize = (igU32)((GetU64Fn)SLOT(object, 0x9C))(object);
        igU32 overheadHigh = (igU32)((GetU64Fn)SLOT(object, 0x148))(object);
        igU32 allocHigh = (igU32)((GetU64Fn)SLOT(object, 0x144))(object);
        igU32 overhead = (igU32)((GetU64Fn)SLOT(object, 0xA8))(object);
        igU32 allocated = (igU32)((GetU64Fn)SLOT(object, 0xA4))(object);
        fn_8005E220(lbl_801F8DB8 + 0x9A4, allocated, overhead, allocHigh,
                    overheadHigh, allocCount, freeCount, net, peak, maxSize);
        fn_8005E4F8();
        return;
    }
    /* Any other pool: 3 values. */
    igU32 maxSize = (igU32)((GetU64Fn)SLOT(object, 0x9C))(object);
    igU32 overhead = (igU32)((GetU64Fn)SLOT(object, 0xA8))(object);
    igU32 allocated = (igU32)((GetU64Fn)SLOT(object, 0xA4))(object);
    fn_8005E220(lbl_801F8DB8 + 0xB3C, allocated, overhead, maxSize);
    fn_8005E4F8();
}
