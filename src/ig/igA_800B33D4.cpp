// Engine unit .text 0x800B33D4..0x800B36B8: allocates and frees ids in the
// pool at self+0x444 (2 functions). Reconstructed from the retail
// disassembly; every call's arguments were traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igS32 s32;
typedef igU32 u32;
typedef igU16 u16;

extern "C" {
s32 fn_80028AD4();
void* fn_8004B2C0(void* block, s32 size);
void* fn_8004B38C(void* self);
void fn_800590E4(void* obj);
void* fn_8005A8B4(void* self);
void fn_800DF1D8(void* self, void* entry, s32 a, void* list);
void* memset(void* dst, int value, unsigned long size);
}

// The id pool: sorted id array in entries, free ids in freeIds.
struct IdPool {
    u16 count;     // +0  number of ids handed out
    u16 capacity;  // +2  free-list capacity
    u16 used;      // +4  free ids available
    u16 _06;
    u16* freeIds;  // +8
    void** entries;  // +0xC
};

// One pool entry: a container of references plus bookkeeping.
struct IdEntry {
    u16 _00;
    u16 _02;
    s32 refCount;  // +4
    s32 count;     // +8
    char pad0C[4];
    char* data;    // +0x10
};

typedef void (*FnVV)(void* obj, void* item);
typedef void* (*FnVP)(void* block, u32 size);

static void* vtableSlot(void* obj, u32 offset) {
    return (*(void***)obj)[offset / 4];
}

static void releaseObj(void* obj) {
    s32* refCount = (s32*)((char*)obj + 4);
    *refCount -= 1;
    if ((*refCount & 0x7FFFFF) == 0) fn_800590E4(obj);
}

extern "C" u16 fn_800B33D4(void* self) {
    IdPool* pool = *(IdPool**)((char*)self + 0x444);
    if (pool->used == 0) {
        pool->entries = (void**)fn_8004B2C0((void*)pool->entries, (pool->count + 4) * 4);
        memset((char*)pool->entries + pool->count * 4, 0, 0x10);
        if (pool->capacity < 4) {
            void* mgr = fn_8004B38C(pool);
            pool->freeIds = (u16*)((FnVP)vtableSlot(mgr, 0xC4))(pool->freeIds, 8);
            pool->capacity = 4;
        }
        for (s32 i = 0; i < 4; i++)
            pool->freeIds[i] = (u16)(pool->count + i);
        pool->used = 4;
        pool->count += 4;
    }
    u16 freeCount = pool->used;
    u16* freeIds = pool->freeIds;
    u16* slot = freeIds + freeCount;
    u16 id = slot[-1];
    pool->used = freeCount - 1;
    fn_800DF1D8(self, slot, freeCount, freeIds);
    pool->entries[id] = (void*)fn_80028AD4();
    return id;
}

extern "C" void fn_800B34FC(void* self, s32 id) {
    IdPool* pool = *(IdPool**)((char*)self + 0x444);
    int ok;
    if (id < (s32)pool->count && id >= 0) {
        ok = 1;
        for (u16 i = 0; i < pool->used; i++) {
            if (id == (s32)pool->freeIds[i]) {
                ok = 0;
                break;
            }
        }
    } else {
        ok = 0;
    }
    if (ok) {
        IdEntry* entry = (IdEntry*)pool->entries[id];
        for (s32 i = 0; i < entry->count; i++) {
            void* item = *(void**)(entry->data + i * 0x1C);
            void* mgr = fn_8005A8B4(self);
            ((FnVV)vtableSlot(mgr, 0xE4))(mgr, item);
            *(void**)(entry->data + i * 0x1C) = 0;
            void* ref = *(void**)(entry->data + i * 0x1C + 0x14);
            if (ref) releaseObj(ref);
            *(void**)(entry->data + i * 0x1C + 0x14) = 0;
        }
        releaseObj(entry);
        pool = *(IdPool**)((char*)self + 0x444);
        if (id < (s32)pool->count && id >= 0) {
            if (pool->used >= pool->capacity) {
                void* mgr = fn_8004B38C(pool);
                pool->capacity += 8;
                pool->freeIds = (u16*)((FnVP)vtableSlot(mgr, 0xC4))(pool->freeIds, pool->capacity * 2);
            }
            pool->freeIds[pool->used] = (u16)id;
            pool->used++;
        }
    }
}
