// Engine unit .text 0x8006BBC0..0x8006BE44: the string-pool segment
// (5 functions, 0x284 bytes). A segment owns one raw block taken from the pool
// at Map->owner->+0xC; its free chunks are walked backwards from the block end
// with two 16-bit tags per chunk. fn_8006BBC0 builds a segment on a raw object,
// fn_8006BC20 drops it, fn_8006BC70 takes a chunk, fn_8006BD54 releases a
// string chunk and fn_8006BDC0 turns the segment into its first free chunk.
// Retail names unknown; they keep their fn_ symbols.
// Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#include "ig/ig_types.h"
#include "ig/ig_vtable.h"

extern "C" {
void* fn_8006BE68(void* segment, igU32 size);
void fn_8006BF98(void* segment, void* chunk, igU32 size);
void fn_8006BE44(void* self);
void fn_8006C120(void* self);
void fn_8006B7F8(void* map, void* node);
void fn_8006B8A4(void* map, void* segment);
void* fn_8006C0E8(igU32 size, void* pool);
#ifdef PORT
// strlen comes from the port prelude
#else
unsigned long strlen(const char* text);
#endif
}

// A pool segment: the map it belongs to, the parent segment, the block and
// its free-chunk tags.
struct Segment {
    void* map;      // +0
    Segment* next;  // +4
    Segment* parent; // +8
    igU32 size;     // +C
    igU32 base;     // +10
    igU32 field14;  // +14
    igU32 field18;  // +18
    igS32 field1C;  // +1C
    igU8 field20;   // +20
};

extern "C" void fn_8006BDC0(Segment* self);

extern "C" Segment* fn_8006BBC0(Segment* self, Segment* parent, void* map, igU32 size) {
    self->map = map;
    self->next = 0;
    self->parent = parent;
    self->size = size;
    self->base = 0;
    self->field14 = 0;
    self->field18 = 0;
    self->field1C = -1;
    self->field20 = 1;
    fn_8006BDC0(self);
    return self;
}

extern "C" Segment* fn_8006BC20(Segment* self, igS16 flags) {
    if (self != 0) {
        fn_8006BE44(self);
        if (flags > 0)
            fn_8006C120(self);
    }
    return self;
}

extern "C" void fn_8006BDC0(Segment* self) {
    // The map's owner object keeps its allocator at +0xC (two dereferences:
    // the map's first word is the owner, not a field of the map).
    void* owner = *(void**)self->map;
    void* pool = *(void**)((char*)owner + 0xC);
    igU32 base = (igU32)((igObjectVt*)pool)->v0x0B4((void*)self->size);
    self->base = base;
    igU32 end = self->base + self->size;
    self->field18 = end;
    self->field14 = end;
    *(igU16*)(end - 2) = (igU16)(self->size >> 2);
    *(igU16*)(end - 4) = 0;
}

// Takes the first chunk of `size` bytes (8 bytes of header included) and
// returns its payload; out1 gets the segment, out2 the chunk.
extern "C" char* fn_8006BC70(Segment* pool, igU32 size, Segment** out1, void** out2) {
    igU32 need = ((size + 3) & ~3u) + 8;
    Segment* seg = pool;
    void* chunk = 0;
    for (;;) {
        if (!(seg->field1C >= 0 && need > (igU32)seg->field1C))
            chunk = fn_8006BE68(seg, need);
        if (chunk != 0)
            break;
        if (seg->next == 0) {
            igU32 segSize = pool->size;
            if (segSize < need)
                segSize = need;
            void* owner = *(void**)pool->map;
            Segment* obj = (Segment*)fn_8006C0E8(0x24, *(void**)((char*)owner + 0xC));
            if (obj != 0)
                obj = fn_8006BBC0(obj, seg, pool->map, segSize);
            seg->next = obj;
        }
        seg = seg->next;
    }
    *out1 = seg;
    *out2 = chunk;
    seg->field20 = 0;
    return (char*)chunk + 8;
}

// Releases the string chunk: unregister its key, free the chunk and drop the
// segment from the map when it became empty.
extern "C" void fn_8006BD54(Segment* self, void* chunk) {
    fn_8006B7F8(self->map, chunk);
    igU32 size = (igU32)strlen((char*)chunk + 8) + 9;
    fn_8006BF98(self, chunk, size);
    if (self->field20 != 0)
        fn_8006B8A4(self->map, self);
}
