// ig unit .text 0x80022394-0x80022598
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_types.h"

#define VF(obj, off) ((*(void***)(obj))[(off) / 4])

struct Field {
    void** vtable;  // 0
    igU8 _04[4];
    igS32 offset;   // 8
};

struct FieldList {
    igU8 _00[8];
    igS32 count;   // 8
    igU8 _0C[4];
    Field** data;  // 10
};

struct Meta {
    igU8 _00[0x34];
    FieldList* fields;  // 34
};

struct Compound {
    void** vtable;      // 0
    igU8 _04[4];
    igS32 offset;       // 8
    igU8 _0C[8];
    igU16 size;         // 14
    igU8 _16[0x1E];
    FieldList* fields;  // 34
};

typedef igS32 (*PairFn)(Field*, igU8*, igU8*, void*, void*);
typedef Meta* (*MetaFn)(Compound*);
typedef void (*ArrayFn)(Field*, igU8*, igS32);

// Sums a per-field operation over two instances of the compound.
extern "C" igS32 fn_80022394(Compound* self, igU8* a, igU8* b, void* c, void* d) {
    igS32 base = self->offset;
    igS32 count = self->fields->count;
    igS32 total = 0;
    for (igS32 i = 0; i < count; i++) {
        Field* f = self->fields->data[i];
        total += ((PairFn)VF(f, 0xBC))(f, a + f->offset - base, b + f->offset - base, c, d);
    }
    return total;
}

extern "C" igS32 fn_80022440(Compound* self, igU8* a, igU8* b, void* c, void* d) {
    igS32 base = self->offset;
    igS32 count = self->fields->count;
    igS32 total = 0;
    for (igS32 i = 0; i < count; i++) {
        Field* f = self->fields->data[i];
        total += ((PairFn)VF(f, 0xC0))(f, a + f->offset - base, b + f->offset - base, c, d);
    }
    return total;
}

// Applies a per-field operation to `n` consecutive instances.
extern "C" void fn_800224EC(Compound* self, igU8* data, igS32 n) {
    FieldList* fields = ((MetaFn)VF(self, 0x50))(self)->fields;
    for (igS32 j = 0; j < n; j++) {
        for (igS32 i = 0; i < fields->count; i++) {
            Field* f = fields->data[i];
            ((ArrayFn)VF(f, 0xC4))(f, data + f->offset, 1);
        }
        data += self->size;
    }
}
