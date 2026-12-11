// Engine unit .text 0x8004679C..0x800468DC: engine string table constructor
// and teardown (3 functions, 0x140 bytes). fn_8004679C builds the table (map,
// string-pool root and size), fn_80046898 drops every pool segment and
// fn_8004683C tears the table down. Retail names unknown; they keep their fn_
// symbols. Flags: cflags_engine in configure.py (GC/2.7).
//
// EQUIVALENT: reconstructed from the retail disassembly, not matched.

#include "ig/ig_types.h"

extern "C" {
extern void* lbl_802334E4;
extern void* lbl_80233854;

void* fn_8006BB68(igU32 size, void* pool);
void* fn_8006B524(void* map, void* owner, igU32 capacity);
void* fn_8006C0E8(igU32 size, void* pool);
void* fn_8006BBC0(void* segment, void* parent, void* map, igU32 size);
void* fn_8006B588(void* map, igS16 flags);
void fn_8006BC20(void* segment, igS16 flags);
void fn_8005DE90();
void fn_800469A8(void* table);
}

struct StringTable {
    void* map;    // +0
    void* pool;   // +4
    igU32 size;   // +8
    void* owner;  // +C
};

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

extern "C" void fn_80046898(StringTable* self);

extern "C" StringTable* fn_8004679C(StringTable* self) {
    self->map = 0;
    self->pool = 0;
    self->size = 0x4000;
    self->owner = lbl_802334E4;
    void* map = fn_8006BB68(0x18, self->owner);
    if (map != 0)
        map = fn_8006B524(map, self, 0x400);
    self->map = map;
    void* pool = fn_8006C0E8(0x24, self->owner);
    if (pool != 0)
        pool = fn_8006BBC0(pool, 0, self->map, self->size);
    self->pool = pool;
    return self;
}

extern "C" void fn_80046898(StringTable* self) {
    Segment* segment = (Segment*)self->pool;
    while (segment != 0) {
        Segment* next = segment->next;
        fn_8006BC20(segment, 1);
        segment = next;
    }
}

extern "C" StringTable* fn_8004683C(StringTable* self, igS16 flags) {
    if (self != 0) {
        fn_80046898(self);
        fn_8006B588(self->map, 1);
        if (flags > 0)
            fn_800469A8(self);
    }
    return self;
}
