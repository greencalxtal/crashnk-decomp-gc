// ig unit .text 0x8001FA4C-0x8001FB28
// Retail names unknown; functions keep their fn_ symbols.

#include "ig/ig_object.h"

extern "C" {
void fn_8002878C(void* list, igS32 count, void* source);
}

struct List {
    igU8 _00[8];
    igS32 count;     // 8
    igS32 capacity;  // C
    igU32* data;     // 10
};

struct HashArray {
    igU8 _00[8];
    igS32 count;  // 8
};

struct StringTable {
    void** vtable;    // 0
    igU8 _04[0xC];
    List* list;       // 10
    HashArray* hash;  // 14
};

typedef void (*InsertFn)(StringTable*, const igU32*, igS32);

// Appends a zero-terminated word string and returns its offset.
extern "C" igS32 fn_8001FA4C(StringTable* self, igU32* str) {
    igS32 len = 0;
    while (str[len] != 0)
        len++;
    List* list = self->list;
    igS32 need = len + 1;
    igS32 old = list->count;
    igS32 cap = list->capacity;
    if (need + old > cap && cap * 2 >= list->count)
        fn_800281F0(list, cap * 2, 4);
    fn_8002878C(self->list, need, str);
    if (self->hash && self->hash->count != 0)
        ((InsertFn)self->vtable[0x6C / 4])(self, self->list->data + old, old);
    return old;
}
