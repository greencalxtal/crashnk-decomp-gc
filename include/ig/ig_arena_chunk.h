#ifndef IG_ARENA_CHUNK_H
#define IG_ARENA_CHUNK_H

/* ============================================================================
 * include/ig/ig_arena_chunk.h - chunk layout and assert reporting shared by
 * the arena allocator units (0x80010760..0x800194D0), a modified dlmalloc.
 * Read from the retail code; the field names are descriptive, not retail's.
 *
 * Chunk header (big endian):
 *   word +0  bit 31      previous chunk in use
 *            bits 30..28 (header + padding) / 4 - 1 of an allocated chunk
 *            bits 27..8  low 20 bits of the payload size
 *            bits 7..3   low alignment bits
 *            bit 2       flag4
 *            bit 1       flag2
 *            bit 0       long header
 *   word +4  (long header)
 *   half +8  bits 15..4  payload size bits 31..20
 *   word +8  bits 19..8  high alignment bits
 *   byte +11 bit 7       chunk obtained directly from the system ("direct")
 *            bit 6, bits 5..1, bit 0
 * A free chunk keeps its forward and back links right after the header.
 * ========================================================================== */

#include "ig/ig_arena.h"

extern "C" int fn_800643C8(const char* format, ...);
extern "C" char lbl_801EEB98[]; /* assert strings */
extern "C" igU8 lbl_80232898[]; /* one "ignore this assert" byte per site */

#define ARENA_STR(off) (lbl_801EEB98 + (off))

typedef igU8 Chunk;

inline igU32& chunkWord(const void* p, int off) { return *(igU32*)((const char*)p + off); }

/* The same header as bitfields: retail reads and writes it this way. Without
 * the long form only the first word exists. */
struct ChunkHeader {
    igU8 prevInUse : 1;
    igU8 words : 3; /* (header + padding) / 4 - 1 */
    igU32 size : 20;
    igU8 align : 5;
    igU8 flag4 : 1;
    igU8 flag2 : 1;
    igU8 isLong : 1;
    igU32 unused4;
    igU16 sizeHigh : 12;
    igU32 alignHigh : 12;
    igU8 direct : 1;
    igU8 flag40 : 1;
    igU8 spare : 5;
    igU8 tail : 1; /* set with the long form */
};
IG_STATIC_ASSERT(sizeof(ChunkHeader) == 12, chunkheader_is_12_bytes);

inline ChunkHeader* chunkHead(const Chunk* p) { return (ChunkHeader*)p; }

inline int chunkLong(const Chunk* p) { return chunkHead(p)->isLong == 1; }
inline int chunkHeaderSize(const Chunk* p) { return chunkHead(p)->isLong == 0 ? 4 : 12; }
inline int chunkPrevInUse(const Chunk* p) { return chunkHead(p)->prevInUse; }
inline void chunkSetPrevInUse(Chunk* p, int value) { chunkHead(p)->prevInUse = value; }
inline igU32 chunkDirect(const Chunk* p) {
    if (chunkHead(p)->isLong == 1)
        return chunkHead(p)->direct;
    return 0;
}

/* Payload size as stored. */
inline igU32 chunkPayload(const Chunk* p) {
    const ChunkHeader* h = chunkHead(p);
    return h->isLong == 0 ? h->size : h->size + (h->sizeHigh << 20);
}

/* Header and padding of an allocated chunk. */
inline igU32 chunkOverhead(const Chunk* p) { return (chunkHead(p)->words + 1) * 4; }

/* Whole size of the chunk: the next chunk starts this many bytes later. */
inline igU32 chunkSize(const Chunk* p) {
    igU32 size = chunkHead(p)->size;
    if (chunkHead(p)->isLong == 1)
        size += chunkHead(p)->sizeHigh << 20;
    size = (size + 3) & ~3;
    return size + (chunkHead(p)->words + 1) * 4;
}

inline Chunk*& chunkFd(const Chunk* p) { return *(Chunk**)(p + chunkHeaderSize(p)); }
inline Chunk*& chunkBk(const Chunk* p) { return *(Chunk**)(p + chunkHeaderSize(p) + 4); }

/* Writes a whole chunk header (retail fn_80016344, also inlined by the arena
 * set-up and the trim). payload == 0xFFFFFFFF derives it from `size`; size == 0
 * derives the size from the payload. The previous-in-use bit is cleared. */
inline void arenaSetHeader(Chunk* c, igU32 align, igU32 payload, igU32 size, int flag2,
                           int flag4, igU32 direct, igU32 flag40) {
    ChunkHeader* h = chunkHead(c);
    igU32 high = align >> 1;
    h->align = high;
    h->flag2 = flag2 ? 1 : 0;
    h->flag4 = flag4;
    h->prevInUse = 0;

    if (payload == 0xFFFFFFFF && size != 0) {
        if (size >= 0x100004 || high >= 32 || direct || flag40) {
            payload = size - 12;
            h->sizeHigh = payload >> 20;
            h->alignHigh = high >> 5;
            h->isLong = 1;
            h->tail = 1;
            h->direct = direct;
            h->flag40 = flag40;
            h->spare = 0;
            h->words = 2;
        } else {
            payload = size - 4;
            h->isLong = 0;
            h->words = 0;
        }
    } else {
        if (payload >= 0x100000 || high >= 32 || direct || flag40) {
            h->sizeHigh = payload >> 20;
            h->alignHigh = high >> 5;
            h->isLong = 1;
            h->tail = 1;
            h->direct = direct;
            h->flag40 = flag40;
            h->spare = 0;
            if (size == 0)
                size = ((payload + 3) & ~3) + 12;
        } else {
            h->isLong = 0;
            if (size == 0)
                size = ((payload + 3) & ~3) + 4;
        }
        h->words = ((size - ((payload + 3) & ~3)) >> 2) - 1;
    }
    h->size = payload;
}

/* Rewrites the size of a chunk to `size` bytes in total, switching between the
 * short and the long header as needed. Alignment bits and flags are kept. */
inline void arenaSetSize(Chunk* c, igU32 size) {
    ChunkHeader* h = chunkHead(c);
    if (h->isLong == 1) {
        igU32 n = size - 4;
        if (n < 0x100000 && !h->alignHigh && !h->direct && !h->flag40) {
            h->size = n;
            h->words = 0;
            h->tail = 0;
        } else {
            n = size - 12;
            h->size = n;
            h->sizeHigh = n >> 20;
            h->words = 2;
        }
    } else {
        igU32 n = size - 4;
        if (n >= 0x100000) {
            n = size - 12;
            h->size = n;
            h->sizeHigh = n >> 20;
            h->isLong = 1;
            h->tail = 1;
            h->direct = 0;
            h->flag40 = 0;
            h->spare = 0;
            h->alignHigh = 0;
            h->words = 2;
        } else {
            h->size = n;
            if (h->isLong == 1) { /* never here, but retail tests it again */
                h->sizeHigh = 0;
                h->words = 2;
            } else {
                h->words = 0;
            }
        }
    }
}

/* Records the requested payload of a chunk of `size` bytes that is being
 * handed out as it is. */
inline void arenaSetRequest(Chunk* c, igU32 request, igU32 size) {
    ChunkHeader* h = chunkHead(c);
    h->size = request;
    if (request >= 0x100000) {
        h->sizeHigh = request >> 20;
        if (!h->isLong) {
            h->isLong = 1;
            h->tail = 1;
            h->direct = 0;
            h->flag40 = 0;
            h->spare = 0;
            h->alignHigh = 0;
        }
    }
    h->words = ((size - ((request + 3) & ~3)) >> 2) - 1;
}

/* Takes a free chunk out of its bin. */
inline void arenaUnlink(Chunk* c) {
    Chunk* fd = chunkFd(c);
    Chunk* bk = chunkBk(c);
    chunkBk(fd) = bk;
    chunkFd(bk) = fd;
}

/* Arena state fields beyond the ones igArenaState names. */
#define ARENA_FIELD(m, type, off) (*(type*)((char*)(m) + (off)))
#define ARENA_LAST_REMAINDER(m) ARENA_FIELD(m, Chunk*, 0x30)
#define ARENA_TOP(m) ARENA_FIELD(m, Chunk*, 0x2C)
#define ARENA_FLAGS(m) ARENA_FIELD(m, igU32, 0x7E0)
#define ARENA_BIN_COUNT 95
/* Fast bins by size / 8 - 2. */
inline Chunk*& arenaFastBin(igArenaState* m, igU32 i) { return *(Chunk**)((char*)m + (i * 4 + 4)); }

/* Bins count from 1, the unsorted one. */
inline Chunk* ARENA_BIN(igArenaState* m, int i) { return (Chunk*)m + (i * 20 + 0x34); }

/* The pool methods the allocator calls on itself: the end (+0x178) and the
 * start (+0x174) of the address range it has obtained. */
class igArenaPoolRange : public igArenaMemoryPool {
public:
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual igU32 lowAddress();  /* +0x174 */
    virtual igU32 highAddress(); /* +0x178 */
};

/* A pointer that carries this pool's alignment tag and whose payload ends
 * inside the arena. */
inline int chunkTag(const Chunk* p) {
    const ChunkHeader* h = chunkHead(p);
    return h->isLong == 0 ? h->align * 2 : (h->align + h->alignHigh * 32) * 2;
}
#define looksLikeChunk(pool, p)                                               \
    ((igU32)(p) >= (pool)->lowAddress() && (igU32)(p) < (pool)->highAddress() && \
     (pool)->_64 == chunkTag(p) && chunkPayload(p) < 0x20000000 &&               \
     (igU32)((p) + chunkPayload(p)) <= (pool)->highAddress())

/* Checks the heap on entry and again on leaving the scope. */
class ArenaCheckScope {
public:
    ArenaCheckScope(igArenaMemoryPool* pool) : pool_(pool) { pool_->vf_15C(); }
    ~ArenaCheckScope() { pool_->vf_15C(); }

private:
    igArenaMemoryPool* pool_;
};

/* Header a request of the pool needs. */
inline igU32 headerFor(const igArenaMemoryPool* pool, igU32 request) {
    if (request >= 0x100000 || (pool->_64 >> 1) >= 32)
        return 12;
    return 4;
}

/* The memory of a chunk starts 4 or 12 bytes after it; both headers end in
 * the "long" bit. */
inline Chunk* chunkOfMemory(void* memory) {
    Chunk* c = (Chunk*)memory - 4;
    if (chunkLong(c))
        c = (Chunk*)memory - 12;
    return c;
}

/* dlmalloc's largebin_index with 8-byte small bins. */
inline igU32 binIndex(igU32 size) {
    if (size < 0x100)
        return size >> 3;
    igU32 x = size >> 8;
    if (x >= 0x10000)
        return ARENA_BIN_COUNT;
    igU32 m = ((x - 0x100) >> 16) & 8;
    x <<= m;
    igU32 n = ((x - 0x1000) >> 16) & 4;
    x <<= n;
    igU32 k = ((x - 0x4000) >> 16) & 2;
    x <<= k;
    igU32 log = (13 - (m + n + k)) + ((x >> 14) & ~(x >> 15));
    return log * 4 + ((size >> (log + 6)) & 3) + 32;
}

/* A failed assert asks the debugger what to do: 2 means ignore from now on. */
#define ARENA_REPORT(flag, ...)             \
    do {                                    \
        int r_ = fn_800643C8(__VA_ARGS__);  \
        if (r_ != 1 && r_ == 2)             \
            (flag) = 1;                     \
    } while (0)

inline bool arenaReports(const igArenaMemoryPool* pool, igS32 level) { return pool->_6C >= level ? true : false; }

/* Assert of a pool with checking enabled (+0x68) and a report level (+0x6C).
 * `fails` is the condition under which retail reports. */
#define ARENA_CHECK(pool, fails, flag, ...)                  \
    if ((pool)->_68 >= 1 && arenaReports(pool, 1)) {     \
        if (fails)                                           \
            if (arenaReports(pool, 1))                       \
                if (!(flag))                                 \
                    ARENA_REPORT(flag, __VA_ARGS__);         \
    }

#endif /* IG_ARENA_CHUNK_H */
