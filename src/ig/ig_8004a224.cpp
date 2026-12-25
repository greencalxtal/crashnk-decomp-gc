// ig unit .text 0x8004A224-0x8004A96C
// Engine unit: the malloc pool's free methods, reset and block queries.
#include "ig/ig_arena_chunk.h"
#include "ig/ig_malloc_pool.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
extern void* lbl_80233B78; /* system allocator */
extern const igU64 lbl_801E6630; /* no size limit (all ones) */
extern igU8 lbl_80233418;
void fn_80048BC8(igMallocPool* self);
void fn_80048C48(igMallocPool* self);
void* fn_8004E544(igU8 slot);
void fn_8004A638(igMallocPool* self, igU8* ptr);
void fn_8004A788(igMallocPool* self, igU8* ptr);
}

static inline void sysFree(void* block) {
    ((void (*)(void*, void*))VFN(lbl_80233B78, 0x20))(lbl_80233B78, block);
}
static inline igU32 sysOverhead(void* block) {
    return ((igU32 (*)(void*, void*))VFN(lbl_80233B78, 0x4C))(lbl_80233B78, block);
}

/* Frees a whole batch made by fn_80049C18. */
extern "C" void fn_8004A224(igMallocPool* self, igU32 count, void** ptrs) {
    fn_80048BC8(self);
    Chunk* chunk = chunkOfMemory(ptrs[0]);
    Chunk* half = chunkHead(chunk)->flag2 ? chunk - 6 : chunk - 4;
    Chunk* block = half - 4;
    self->used -= *(igU32*)block;
    igU32 overhead = sysOverhead(half);
    self->total -= *(igU32*)block + overhead;
    self->freeCount += *(igU16*)(half + 2);
    sysFree(block);
    fn_80048C48(self);
}

/* Reset. */
extern "C" void fn_8004A330(igMallocPool* self) {
    self->refCount = 0;
    self->refCount = (self->refCount & ~0x7FFFFF) | 1;
    self->refCount &= 0x00FFFFFF;
    self->used = 0;
    self->total = 0;
    self->peakUsed = 0;
    self->peakTotal = 0;
    self->_20 = 0;
    self->allocCount = 0;
    self->freeCount = 0;
    self->peakLive = 0;
    self->limit = lbl_801E6630;
    self->_38 = 0;
    self->alignment = 1;
    if (self->tracker)
        self->tracker->release();
    self->tracker = 0;
    self->usable = 0;
    lbl_80233418++;
    if (self->lock)
        self->lock->release();
    self->lock = 0;
    self->debugLevel = 1;
}

/* free */
extern "C" void fn_8004A448(igMallocPool* self, igU8* ptr) {
    if (!ptr)
        return;
    fn_80048BC8(self);
    Chunk* chunk = chunkOfMemory(ptr);
    if (!chunk) {
        fn_80048C48(self);
        return;
    }
    /* Retail returns here with the pool still locked. */
    if (lbl_802329D0->_00[0] && fn_8004E544((igU8)chunkTag(chunk)) != self)
        return;
    if (chunkHead(chunk)->flag4) {
        fn_80048C48(self);
        fn_8004A788(self, ptr);
    } else if (chunkHead(chunk)->flag2) {
        fn_80048C48(self);
        fn_8004A638(self, ptr);
    } else {
        self->used -= chunkPayload(chunk);
        igU32 size = chunkSize(chunk);
        self->total -= size + sysOverhead(chunk);
        sysFree(chunk);
        self->freeCount++;
        fn_80048C48(self);
    }
}

/* free of an aligned block */
extern "C" void fn_8004A638(igMallocPool* self, igU8* ptr) {
    fn_80048BC8(self);
    Chunk* chunk = chunkOfMemory(ptr);
    Chunk* block = chunk - *(igU16*)(chunk - 2);
    self->used -= chunkPayload(chunk);
    igU32 size = chunkSize(chunk);
    self->total -= size + sysOverhead(chunk);
    self->freeCount++;
    sysFree(block);
    fn_80048C48(self);
}

/* free of one block of a batch: the last one releases the system block. */
extern "C" void fn_8004A788(igMallocPool* self, igU8* ptr) {
    fn_80048BC8(self);
    Chunk* chunk = chunkOfMemory(ptr);
    Chunk* half = chunkHead(chunk)->flag2 ? chunk - 6 : chunk - 4;
    igU32 offset = *(igU16*)half;
    Chunk* first = half;
    if (offset)
        first = half - offset;
    igU16 live = *(igU16*)(first + 2);
    /* Retail returns here with the pool still locked. */
    if (!live)
        return;
    live--;
    *(igU16*)(first + 2) = live;
    if (!live) {
        first -= 4;
        self->used -= *(igU32*)first;
        self->total -= *(igU32*)first;
        self->freeCount++;
        sysFree(first);
    }
    fn_80048C48(self);
}

/* Whether the block belongs to this pool. */
extern "C" int fn_8004A88C(igMallocPool* self, igU8* ptr) {
    Chunk* chunk = chunkOfMemory(ptr);
    if (!chunk)
        return 0;
    return fn_8004E544((igU8)chunkTag(chunk)) == self;
}

extern "C" igU32 fn_8004A914(igMallocPool* self, igU8* ptr) {
    Chunk* chunk = chunkOfMemory(ptr);
    if (!chunk)
        return 0;
    return chunkPayload(chunk);
}
