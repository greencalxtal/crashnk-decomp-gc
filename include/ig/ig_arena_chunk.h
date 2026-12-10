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
inline igU16& chunkHalf(const void* p, int off) { return *(igU16*)((const char*)p + off); }

inline int chunkLong(const Chunk* p) { return (p[3] & 1) == 1; }
inline int chunkHeaderSize(const Chunk* p) { return (p[3] & 1) ? 12 : 4; }
inline int chunkPrevInUse(const Chunk* p) { return (p[0] >> 7) & 1; }
inline int chunkDirect(const Chunk* p) { return chunkLong(p) ? (p[11] >> 7) & 1 : 0; }

/* Payload size as stored. */
inline igU32 chunkPayload(const Chunk* p) {
    igU32 size = (chunkWord(p, 0) >> 8) & 0xFFFFF;
    if (chunkLong(p))
        size += ((igU32)chunkHalf(p, 8) << 16) & 0xFFF00000;
    return size;
}

/* Header and padding of an allocated chunk. */
inline igU32 chunkOverhead(const Chunk* p) { return (((p[0] >> 4) & 7) + 1) * 4; }

/* Whole size of the chunk: the next chunk starts this many bytes later. */
inline igU32 chunkSize(const Chunk* p) {
    return ((chunkPayload(p) + 3) & ~3) + chunkOverhead(p);
}

inline Chunk*& chunkFd(const Chunk* p) { return *(Chunk**)(p + chunkHeaderSize(p)); }
inline Chunk*& chunkBk(const Chunk* p) { return *(Chunk**)(p + chunkHeaderSize(p) + 4); }

/* Writes a whole chunk header (retail fn_80016344, also inlined by the arena
 * set-up and the trim). payload == 0xFFFFFFFF derives it from `size`; size == 0
 * derives the size from the payload. The previous-in-use bit is cleared. */
inline void arenaSetHeader(Chunk* c, igU32 align, igU32 payload, igU32 size, int flag2,
                           int flag4, igU32 direct, igU32 flag40) {
    c[3] = (c[3] & ~0xF8) | ((align << 2) & 0xF8);
    c[3] = (c[3] & ~0x02) | (((flag2 != 0) << 1) & 0x02);
    igU32 high = align >> 1;
    c[3] = (c[3] & ~0x04) | ((flag4 << 2) & 0x04);
    c[0] &= ~0x80;

    if (payload == 0xFFFFFFFF && size != 0) {
        if (size >= 0x100004 || high >= 32 || direct || flag40) {
            payload = size - 12;
            chunkHalf(c, 8) = (chunkHalf(c, 8) & ~0xFFF0) | ((payload >> 16) & 0xFFF0);
            chunkWord(c, 8) = (chunkWord(c, 8) & ~0x000FFF00) | ((high << 3) & 0x000FFF00);
            c[3] |= 0x01;
            c[11] |= 0x01;
            c[11] = (c[11] & ~0x80) | ((direct << 7) & 0x80);
            c[11] = (c[11] & ~0x40) | ((flag40 << 6) & 0x40);
            c[11] &= ~0x3E;
            c[0] = (c[0] & ~0x70) | 0x20;
        } else {
            payload = size - 4;
            c[3] &= ~0x01;
            c[0] &= ~0x70;
        }
    } else {
        if (payload >= 0x100000 || high >= 32 || direct || flag40) {
            chunkHalf(c, 8) = (chunkHalf(c, 8) & ~0xFFF0) | ((payload >> 16) & 0xFFF0);
            chunkWord(c, 8) = (chunkWord(c, 8) & ~0x000FFF00) | ((high << 3) & 0x000FFF00);
            c[3] |= 0x01;
            c[11] |= 0x01;
            c[11] = (c[11] & ~0x80) | ((direct << 7) & 0x80);
            c[11] = (c[11] & ~0x40) | ((flag40 << 6) & 0x40);
            c[11] &= ~0x3E;
            if (size == 0)
                size = ((payload + 3) & ~3) + 12;
        } else {
            c[3] &= ~0x01;
            if (size == 0)
                size = ((payload + 3) & ~3) + 4;
        }
        c[0] = (c[0] & ~0x70) | (((((size - ((payload + 3) & ~3)) >> 2) - 1) << 4) & 0x70);
    }
    chunkWord(c, 0) = (chunkWord(c, 0) & ~0x0FFFFF00) | ((payload << 8) & 0x0FFFFF00);
}

/* Rewrites the size of a chunk to `size` bytes in total, switching between the
 * short and the long header as needed. Alignment bits and flags are kept. */
inline void arenaSetSize(Chunk* c, igU32 size) {
    if ((c[3] & 1) == 1) {
        igU32 n = size - 4;
        if (n < 0x100000 && !((*(igU32*)(c + 8) >> 8) & 0xFFF) && !((c[11] >> 7) & 1) &&
            !((c[11] >> 6) & 1)) {
            *(igU32*)c = (*(igU32*)c & ~0x0FFFFF00) | ((n << 8) & 0x0FFFFF00);
            c[0] &= ~0x70;
            c[11] &= ~0x01;
        } else {
            n = size - 12;
            *(igU32*)c = (*(igU32*)c & ~0x0FFFFF00) | ((n << 8) & 0x0FFFFF00);
            *(igU16*)(c + 8) = (*(igU16*)(c + 8) & ~0xFFF0) | ((n >> 16) & 0xFFF0);
            c[0] = (c[0] & ~0x70) | 0x20;
        }
    } else {
        igU32 n = size - 4;
        if (n >= 0x100000) {
            n = size - 12;
            *(igU32*)c = (*(igU32*)c & ~0x0FFFFF00) | ((n << 8) & 0x0FFFFF00);
            *(igU16*)(c + 8) = (*(igU16*)(c + 8) & ~0xFFF0) | ((n >> 16) & 0xFFF0);
            c[3] |= 0x01;
            c[11] |= 0x01;
            c[11] &= ~0x80;
            c[11] &= ~0x40;
            c[11] &= ~0x3E;
            *(igU32*)(c + 8) &= ~0x000FFF00;
            c[0] = (c[0] & ~0x70) | 0x20;
        } else {
            *(igU32*)c = (*(igU32*)c & ~0x0FFFFF00) | ((n << 8) & 0x0FFFFF00);
            c[0] &= ~0x70;
        }
    }
}

/* Records the requested payload of a chunk of `size` bytes that is being
 * handed out as it is. */
inline void arenaSetRequest(Chunk* c, igU32 request, igU32 size) {
    *(igU32*)c = (*(igU32*)c & ~0x0FFFFF00) | ((request << 8) & 0x0FFFFF00);
    if (request >= 0x100000) {
        *(igU16*)(c + 8) = (*(igU16*)(c + 8) & ~0xFFF0) | ((request >> 16) & 0xFFF0);
        if (!(c[3] & 1)) {
            c[3] |= 0x01;
            c[11] |= 0x01;
            c[11] &= ~0x80;
            c[11] &= ~0x40;
            c[11] &= ~0x3E;
            *(igU32*)(c + 8) &= ~0x000FFF00;
        }
    }
    c[0] = (c[0] & ~0x70) | (((((size - ((request + 3) & ~3)) >> 2) - 1) << 4) & 0x70);
}

/* Takes a free chunk out of its bin. */
inline void arenaUnlink(Chunk* c) {
    Chunk* fd = *(Chunk**)(c + ((c[3] & 1) ? 12 : 4));
    Chunk* bk = *(Chunk**)(c + ((c[3] & 1) ? 12 : 4) + 4);
    *(Chunk**)(fd + ((fd[3] & 1) ? 12 : 4) + 4) = bk;
    *(Chunk**)(bk + ((bk[3] & 1) ? 12 : 4)) = fd;
}

/* Arena state fields beyond the ones igArenaState names. */
#define ARENA_FIELD(m, type, off) (*(type*)((char*)(m) + (off)))
#define ARENA_LAST_REMAINDER(m) ARENA_FIELD(m, Chunk*, 0x30)
#define ARENA_TOP(m) ARENA_FIELD(m, Chunk*, 0x2C)
#define ARENA_FLAGS(m) ARENA_FIELD(m, igU32, 0x7E0)
#define ARENA_BIN_COUNT 95
#define ARENA_BIN(m, i) ((Chunk*)((char*)(m) + 0x48 + (i) * 20))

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
inline int looksLikeChunk(igArenaPoolRange* pool, Chunk* p) {
    if ((igU32)p < pool->lowAddress())
        return 0;
    if ((igU32)p >= pool->highAddress())
        return 0;
    igU32 b = p[3];
    igU32 tag;
    if (!(b & 1))
        tag = (b >> 2) & 0x3E;
    else
        tag = (((b >> 3) & 0x1F) + ((chunkWord(p, 8) >> 3) & 0x1FFE0)) * 2;
    if (pool->_64 != tag)
        return 0;
    igU32 payload = (chunkWord(p, 0) >> 8) & 0xFFFFF;
    if (b & 1)
        payload += ((igU32)chunkHalf(p, 8) << 16) & 0xFFF00000;
    if (payload >= 0x20000000)
        return 0;
    return (igU32)(p + payload) <= pool->highAddress();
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

/* Assert of a pool with checking enabled (+0x68) and a report level (+0x6C).
 * `fails` is the condition under which retail reports. */
#define ARENA_CHECK(pool, fails, flag, ...)                  \
    do {                                                     \
        if ((pool)->_68 >= 1) {                              \
            igS32 level_ = (pool)->_6C;                      \
            igU8 on_ = level_ >= 1;                          \
            if (on_ && (fails) && level_ >= 1 && !(flag))    \
                ARENA_REPORT(flag, __VA_ARGS__);             \
        }                                                    \
    } while (0)

#endif /* IG_ARENA_CHUNK_H */
