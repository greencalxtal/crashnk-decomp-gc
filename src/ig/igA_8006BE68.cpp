// Engine unit .text 0x8006BE68..0x8006C0E8: string-pool chunk allocator
// (3 functions, 0x280 bytes). fn_8006BE68 finds the first free chunk of a
// segment that fits, fn_8006BF54 merges it with its neighbours and fn_8006BF98
// frees a chunk and coalesces. Chunks are walked backwards from the block end:
// each chunk end carries a 16-bit own size at -2 and a 16-bit distance to the
// next chunk end at -4, both in words.
// Retail names unknown; they keep their fn_ symbols.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#include "ig/ig_types.h"

struct Segment {
    void* map;       // +0
    Segment* next;   // +4
    Segment* parent; // +8
    igU32 size;      // +C
    igU32 base;      // +10
    igU32 field14;   // +14
    igU32 field18;   // +18
    igS32 field1C;   // +1C
    igU8 field20;    // +20
};

static inline igU16& tagOwn(igU32 p) { return *(igU16*)(p - 2); }
static inline igU16& tagBack(igU32 p) { return *(igU16*)(p - 4); }

// Merges the chunk at `chunk` with `prev` (may be 0) and `next`; returns the
// merged size.
extern "C" igU32 fn_8006BF54(Segment* seg, igU32 prev, igU32 chunk, igU32 next) {
    if (chunk == seg->field18)
        seg->field18 = next;
    if (prev != 0)
        tagBack(prev) += tagBack(chunk);
    tagOwn(next) += tagOwn(chunk);
    return (igU32)tagOwn(next) << 2;
}

// Finds a free chunk of `size` bytes and returns its start; the largest
// chunk that is left is cached in field1C (-1 = unknown).
extern "C" void* fn_8006BE68(Segment* seg, igU32 size) {
    igU32 cur = seg->field18;
    igU16 want = (igU16)(size >> 2);
    igU32 best = 0;
    igU32 prev = 0;
    while (cur != 0) {
        igU16 own = tagOwn(cur);
        igU16 back = tagBack(cur);
        if (own > (igU16)best)
            best = own;
        if (want > own) {
            prev = cur;
            cur = back != 0 ? cur + ((igU32)back << 2) : 0;
            continue;
        }
        igU32 chunk = cur - ((igU32)own << 2);
        if (want != own) {
            tagOwn(cur) = own - want;
            seg->field1C = -1;
            return (void*)chunk;
        }
        if (prev != 0) {
            if (back == 0)
                tagBack(prev) = 0;
            else
                tagBack(prev) += back;
        }
        if (cur == seg->field18) {
            if (back != 0)
                seg->field18 = cur + ((igU32)back << 2);
            else
                seg->field18 = 0;
        }
        seg->field1C = -1;
        return (void*)chunk;
    }
    seg->field1C = (igS32)((igU16)best << 2);
    return 0;
}

// Frees the chunk at `chunk` of `size` bytes, merging it with its neighbours.
extern "C" void fn_8006BF98(Segment* seg, igU32 chunk, igU32 size) {
    igU32 cur = seg->field18;
    igU32 rounded = size + 3;
    igU32 used = rounded & 0x3FFFC;
    igU32 end = chunk + used;
    igU16 words = (igU16)(rounded >> 2);
    igU32 prev = 0; // block before the one being walked
    igU32 prev2 = 0; // block before `prev`
    igU32 next = cur;
    igU32 merged = used; // size of the free chunk after merging

    if (cur == 0 || end < cur) {
        seg->field18 = end;
    } else {
        while (next < end) {
            igU16 back = tagBack(next);
            prev2 = prev;
            prev = next;
            if (back == 0) {
                next = 0;
                break;
            }
            next += (igU32)back << 2;
        }
    }
    tagOwn(end) = words;
    tagBack(end) = next != 0 ? (igU16)((igS32)(next - end) >> 2) : 0;
    if (prev != 0) {
        tagBack(prev) = (igU16)((end - prev) >> 2);
        if (end - used == prev) {
            merged = fn_8006BF54(seg, prev2, prev, end);
            prev = prev2;
        }
    }
    if (next != 0) {
        if (next - ((igU32)tagOwn(next) << 2) == end) {
            merged = fn_8006BF54(seg, prev, end, next);
        }
    }
    if (seg->field1C >= 0 && seg->field1C < (igS32)merged)
        seg->field1C = (igS32)merged;
    if (merged == seg->size)
        seg->field20 = 1;
}
