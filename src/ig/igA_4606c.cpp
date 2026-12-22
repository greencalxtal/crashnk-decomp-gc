// Engine unit .text 0x8004606C..0x80046208: string-keyed lookup in an array,
// reference-counted string field copy, and insert into a growable array
// (3 functions, 0x19C bytes).
//   fn_8004606C  return the first element whose string field (byte offset from
//                the descriptor) is strcmp-equal to the key, else NULL
//   fn_8004612C  copy a string field of an element into a slot and add a ref
//   fn_80046154  insert an element at an index, growing through fn_80045F98
// Retail names unknown; they keep their fn_ symbols.
// Flags: cflags_engine in configure.py (GC/2.7).
#include "ig/ig_object.h"

extern "C" int strcmp(const char* a, const char* b);
extern "C" igU32 fn_8004B34C(void* data);
extern "C" void fn_80045F98(void* self, igS32 n);

struct FieldDesc {
    igU8 pad00[8];
    igU32 offset;  // 0x08: byte offset of the string field in an element
};

extern "C" void fn_8004612C(char** out, FieldDesc* desc, void* elem);

struct Array {
    igU8 pad00[8];
    void** items;  // 0x08
    igS32 count;   // 0x0C
};

extern "C" void* fn_8004606C(Array* self, FieldDesc* desc, const char* key) {
    for (igS32 i = 0; i < self->count; i++) {
        char* s;
        fn_8004612C(&s, desc, self->items[i]);
        bool eq = strcmp(s, key) == 0;
        if (s) {
            igStringHeader* h = (igStringHeader*)(s - 8);
            if (--h->count == 0)
                fn_8006BD54(h->block, h);
        }
        if (eq)
            return self->items[i];
    }
    return 0;
}

#pragma dont_inline on
extern "C" void fn_8004612C(char** out, FieldDesc* desc, void* elem) {
    *out = *(char**)((igU8*)elem + desc->offset);
    char* s = *out;
    if (s) {
        igStringHeader* h = (igStringHeader*)(s - 8);
        h->count = h->count + 1;
    }
}
#pragma dont_inline reset

extern "C" void fn_80046154(Array* self, igS32 index, void* elem) {
    void** items = self->items;
    igS32 count = self->count;
    igS32 cap = !items ? 0 : (igS32)(fn_8004B34C(items) >> 2);
    if (count >= cap)
        fn_80045F98(self, count);
    igS32 i;
    for (i = self->count; i > index; i--)
        self->items[i] = self->items[i - 1];
    self->items[index] = elem;
    self->count = self->count + 1;
}
