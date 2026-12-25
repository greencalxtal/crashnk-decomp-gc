// ig unit .text 0x80049B3C-0x8004A214
// Engine unit: the malloc pool's aligned realloc and batch allocation.
#include "ig/ig_arena_chunk.h"
#include "ig/ig_malloc_pool.h"

#define VFN(p, off) (*(void**)(*(igU8**)(p) + (off)))

extern "C" {
extern void* lbl_80233B78; /* system allocator */
void fn_80048BC8(igMallocPool* self);
void fn_80048C08(igMallocPool* self);
void fn_80048C48(igMallocPool* self);
void* fn_80048C84(igMallocPool* self, void* value);
igU32 fn_8004B34C(void* p);
igU32 fn_8004E494(igMallocPool* pool);
void* memcpy(void*, const void*, unsigned long);
}

/* aligned realloc */
extern "C" void* fn_80049B3C(igMallocPool* self, void* ptr, igU32 size, igU16 align) {
    fn_80048BC8(self);
    fn_80048C48(self);
    void* result = ((void* (*)(igMallocPool*, igU32, igU16))VFN(self, 0xB8))(self, size, align);
    fn_80048C08(self);
    if (!ptr || !result)
        return fn_80048C84(self, result);
    igU32 old = fn_8004B34C(ptr);
    memcpy(result, ptr, size < old ? size : old);
    fn_80048C48(self);
    ((void (*)(igMallocPool*, void*))VFN(self, 0xE4))(self, ptr);
    return result;
}

/* Allocates `count` blocks of the given sizes inside one system block:
 * {total, 0, count}, then per block a {offset back, 0} half word pair
 * (absent before the first) and a chunk. */
extern "C" void fn_80049C18(igResult* out, igMallocPool* self, igU16 count, igU32* sizes, void** ptrs) {
    fn_80048BC8(self);
    igU32 slot = fn_8004E494(self);
    if (self->alignment > 4) {
        igU16* aligns = ((igU16* (*)(igMallocPool*, igU32))VFN(self, 0xB4))(self, count * 2);
        for (igU32 i = 0; i < count; i++)
            aligns[i] = self->alignment;
        fn_80048C48(self);
        igResult result;
        result = ((igResult (*)(igMallocPool*, igU16, igU32*, void**, igU16*))VFN(self, 0xD8))(
            self, count, sizes, ptrs, aligns);
        ((void (*)(igMallocPool*, void*))VFN(self, 0xE4))(self, aligns);
        *out = result;
        return;
    }
    igU32 n = count;
    igU32 total = 0;
    for (igU32 i = 0; i < n; i++) {
        igU32 size = sizes[i];
        igU32 header = (size >= 0x100000 || (slot >> 1) >= 32) ? 12 : 4;
        igU32 bytes = (size + header + 3) & ~3;
        if (bytes < 4)
            bytes = 4;
        total += bytes + 8;
    }
    igU8* block = 0;
    if (!(self->limit < self->used + total)) {
        block = (igU8*)((void* (*)(void*, igU32))VFN(lbl_80233B78, 0x10))(lbl_80233B78, total);
        if (block) {
            self->allocCount += n;
            self->used += total;
            igU32 taken = total + ((igU32 (*)(void*, void*))VFN(lbl_80233B78, 0x4C))(lbl_80233B78, block);
            self->total += taken;
            if (self->peakUsed < self->used)
                self->peakUsed = self->used;
            if (self->peakTotal < self->total)
                self->peakTotal = self->total;
            igS32 live = self->allocCount - self->freeCount;
            if (live > self->peakLive)
                self->peakLive = live;

            *(igU32*)block = total;
            igU8* first = block + 4;
            *(igU16*)(block + 4) = 0;
            *(igU16*)(block + 6) = count;
            Chunk* chunk = block + 8;
            arenaSetHeader(chunk, fn_8004E494(self), sizes[0], 0, 0, 1, 0, 0);
            ptrs[0] = chunk + chunkHeaderSize(chunk);
            Chunk* next = chunk + chunkSize(chunk);
            for (igU32 i = 1; i < n; i++) {
                *(igU16*)next = (igU16)(next - first);
                *(igU16*)(next + 2) = 0;
                next += 4;
                arenaSetHeader(next, fn_8004E494(self), sizes[i], 0, 0, 1, 0, 0);
                ptrs[i] = next + chunkHeaderSize(next);
                next += chunkSize(next);
            }
        }
    }
    if (!block) {
        for (igU32 i = 0; i < n; i++)
            ptrs[i] = 0;
        fn_80048C48(self);
        *out = lbl_802339DC;
    } else {
        fn_80048C48(self);
        *out = lbl_802339D8;
    }
}
