// ig unit .text 0x80048B98-0x80049B3C
// Engine unit: the malloc pool's allocation, calloc and realloc methods. Blocks
// carry the arena chunk header (ig_arena_chunk.h); flag2 marks an aligned block,
// whose offset from the system block is the half word before the header.
#include "ig/ig_arena_chunk.h"
#include "ig/ig_malloc_pool.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
extern void* lbl_80233B78; /* system allocator */
extern char lbl_801F8118[];
extern char lbl_801F8158[];
extern char lbl_801F81C8[];
extern char lbl_801F8224[];
igU32 fn_8004E494(igMallocPool* pool);
void* fn_8004E544(igU8 slot);
void* memmove(void* dst, const void* src, igU32 n);
void* memset(void*, int, unsigned long);
}

static inline void* sysMalloc(igU32 size) {
    return ((void* (*)(void*, igU32))VFN(lbl_80233B78, 0x10))(lbl_80233B78, size);
}
static inline void* sysRealloc(void* block, igU32 size) {
    return ((void* (*)(void*, void*, igU32))VFN(lbl_80233B78, 0x18))(lbl_80233B78, block, size);
}
static inline igU32 sysOverhead(void* block) {
    return ((igU32 (*)(void*, void*))VFN(lbl_80233B78, 0x4C))(lbl_80233B78, block);
}

/* slot 0x50: out of memory; nonzero means retry. */
static inline igU8 outOfMemory(igMallocPool* self, igU32 size, igS32 reason) {
    return ((igU8 (*)(igMallocPool*, igU32, igS32))VFN(self, 0x50))(self, size, reason);
}
static inline void* poolAlloc(igMallocPool* self, igU32 size) {
    return ((void* (*)(igMallocPool*, igU32))VFN(self, 0xB4))(self, size);
}
static inline void* poolAllocAligned(igMallocPool* self, igU32 size, igU16 align) {
    return ((void* (*)(igMallocPool*, igU32, igU16))VFN(self, 0xB8))(self, size, align);
}
static inline void* poolRealloc(igMallocPool* self, void* ptr, igU32 size, igU16 align) {
    return ((void* (*)(igMallocPool*, void*, igU32, igU16))VFN(self, 0xC8))(self, ptr, size, align);
}

static inline igU32 headerSize(igU32 size, igU32 index) {
    return (size >= 0x100000 || index >= 32) ? 12 : 4;
}

static inline void updatePeaks(igMallocPool* self) {
    if (self->peakUsed < self->used)
        self->peakUsed = self->used;
    if (self->peakTotal < self->total)
        self->peakTotal = self->total;
}

static inline void countAlloc(igMallocPool* self) {
    self->allocCount++;
    igS32 live = self->allocCount - self->freeCount;
    if (live > self->peakLive)
        self->peakLive = live;
}

extern "C" void* fn_80048B98(igMallocPool* self) {
    return poolAlloc(self, self->_20);
}

extern "C" void fn_80048BC8(igMallocPool* self) {
    igObject* lock = self->lock;
    if (lock)
        ((igResult (*)(igObject*, igS32))VFN(lock, 0x78))(lock, 1);
}

extern "C" void fn_80048C08(igMallocPool* self) {
    igObject* lock = self->lock;
    if (lock)
        ((igResult (*)(igObject*, igS32))VFN(lock, 0x78))(lock, 1);
}

/* Unlock. */
extern "C" void fn_80048C48(igMallocPool* self) {
    igObject* lock = self->lock;
    if (lock)
        ((igResult (*)(igObject*))VFN(lock, 0x70))(lock);
}

/* Unlock and pass `value` through. */
extern "C" void* fn_80048C84(igMallocPool* self, void* value) {
    igObject* lock = self->lock;
    if (lock)
        ((igResult (*)(igObject*))VFN(lock, 0x70))(lock);
    return value;
}

/* malloc */
extern "C" void* fn_80048CD4(igMallocPool* self, igU32 size) {
    fn_80048BC8(self);
    if (self->alignment > 4) {
        fn_80048C48(self);
        return poolAllocAligned(self, size, self->alignment);
    }
    for (;;) {
        if (self->limit < self->used + size) {
            if (outOfMemory(self, size, 1))
                continue;
            if (self->debugLevel >= 3)
                fn_800643C8(lbl_801F8158, self, size, (igU32)self->used, (igU32)self->limit);
            return fn_80048C84(self, 0);
        }
        igU32 header = headerSize(size, fn_8004E494(self) >> 1);
        Chunk* chunk = (Chunk*)sysMalloc(size + header);
        if (chunk) {
            arenaSetHeader(chunk, fn_8004E494(self), size, 0, 0, 0, 0, 0);
            self->used += size;
            igU32 taken = chunkSize(chunk);
            taken += sysOverhead(chunk);
            self->total += taken;
            updatePeaks(self);
            countAlloc(self);
            return fn_80048C84(self, chunk + chunkHeaderSize(chunk));
        }
        if (outOfMemory(self, size, 3))
            continue;
        if (self->debugLevel >= 3)
            fn_800643C8(lbl_801F8118, self, size);
        return fn_80048C84(self, 0);
    }
}

/* mallocAligned */
extern "C" void* fn_800490B8(igMallocPool* self, igU32 size, igU16 align) {
    fn_80048BC8(self);
    igU32 alignment = self->alignment;
    if (align > alignment)
        alignment = align;
    if ((igU16)alignment <= 4) {
        fn_80048C48(self);
        return poolAlloc(self, size);
    }
    igU32 a = (igU16)alignment;
    for (;;) {
        if (self->limit < self->used + size) {
            if (outOfMemory(self, size, 1))
                continue;
            if (self->debugLevel >= 3)
                fn_800643C8(lbl_801F8224, self, size, a, (igU32)self->used, (igU32)self->limit);
            return fn_80048C84(self, 0);
        }
        igU32 request = size + a;
        igU32 index = fn_8004E494(self) >> 1;
        igU32 header = headerSize(request, index);
        if (header > 4) {
            request += header - 4;
            header = headerSize(request, index);
        }
        igU8* block = (igU8*)sysMalloc(request);
        if (!block) {
            if (outOfMemory(self, size, 3))
                continue;
            if (self->debugLevel >= 3)
                fn_800643C8(lbl_801F81C8, self, size, a);
            return fn_80048C84(self, 0);
        }
        Chunk* chunk = (Chunk*)((((igU32)block + a) & ~(a - 1)) - header);
        if (chunk < block)
            chunk += a;
        *(igU16*)(chunk - 2) = (igU16)(chunk - block);
        arenaSetHeader(chunk, fn_8004E494(self), size, 0, a != 0, 0, 0, 0);
        self->used += size;
        igU32 taken = chunkSize(chunk);
        taken += sysOverhead(chunk);
        self->total += taken;
        updatePeaks(self);
        countAlloc(self);
        return fn_80048C84(self, chunk + chunkHeaderSize(chunk));
    }
}

/* calloc */
extern "C" void* fn_80049530(igMallocPool* self, igU32 count, igU32 size) {
    igU32 bytes = count * size;
    void* result = poolAlloc(self, bytes);
    if (result)
        memset(result, 0, bytes);
    return result;
}

extern "C" void* fn_8004958C(igMallocPool* self, igU32 count, igU32 size, igU16 align) {
    igU32 bytes = count * size;
    void* result = poolAllocAligned(self, bytes, align);
    if (result)
        memset(result, 0, bytes);
    return result;
}

/* realloc */
extern "C" void* fn_800495EC(igMallocPool* self, igU8* ptr, igU32 size) {
    fn_80048BC8(self);
    if (!ptr) {
        fn_80048C48(self);
        return poolAlloc(self, size);
    }
    if (self->alignment > 4) {
        fn_80048C48(self);
        return poolRealloc(self, ptr, size, self->alignment);
    }
    Chunk* chunk = ptr - 4;
    if (ptr[-1] & 1)
        chunk = ptr - 12;
    if (!chunk) {
        fn_80048C48(self);
        return 0;
    }
    if (chunkHead(chunk)->flag2) {
        fn_80048C48(self);
        return poolRealloc(self, ptr, size, 4);
    }
    igU32 slot = chunkHead(chunk)->align;
    if (chunkHead(chunk)->isLong)
        slot += chunkHead(chunk)->alignHigh << 5;
    if (fn_8004E544((igU8)(slot << 1)) != self)
        return fn_80048C84(self, 0);

    igU32 old = chunkPayload(chunk);
    igS32 diff = size - old;
    igU32 oldHeader = chunkHeaderSize(chunk);
    igU32 newSlot = fn_8004E494(self);
    igU32 header = headerSize(size, newSlot >> 1);
    for (;;) {
        if (self->limit < self->used + diff) {
            if (outOfMemory(self, size, 1))
                continue;
            return fn_80048C84(self, 0);
        }
        igU32 request = size + header;
        if (oldHeader > header)
            request += oldHeader - header;
        Chunk* moved = (Chunk*)sysRealloc(chunk, request);
        if (!moved) {
            if (request != 0 && outOfMemory(self, size, 3))
                continue;
            return fn_80048C84(self, 0);
        }
        if (header != oldHeader)
            memmove(moved + header, moved + oldHeader, old < size ? old : size);
        arenaSetHeader(moved, newSlot, size, request, 0, 0, 0, 0);
        self->allocCount++;
        self->freeCount++;
        self->used += diff;
        self->total += diff;
        updatePeaks(self);
        return fn_80048C84(self, moved + chunkHeaderSize(moved));
    }
}
