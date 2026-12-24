// Engine unit .text 0x80112580..0x80112748: a counted array of reference-counted
// pointers held in self+8 (count at +8, items at +0x10): clear, pop, peek and
// the count helpers. Layout from the retail code of fn_80112580..fn_8011273C.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

struct RefObj {
    void** vtable; // 0x00
    igU32 refCount; // 0x04
};

struct RefArray : RefObj {
    igS32 count08; // 0x08
    igS32 capacity0C; // 0x0C
    RefObj** items10; // 0x10
};

struct RefOwner {
    igU8 _00[8];
    RefArray* list08; // 0x08
};

extern "C" {
void fn_800590E4(void* object);
void fn_800288A4(void* list, igS32 index);
void fn_8005BA54(void* list, igU32 value);
igS32 fn_8011273C(RefOwner* self);
igU8 fn_80112710(RefOwner* self);
}

/* Drops one reference; the object is destroyed when the masked count is 0. */
static inline void releaseRef(RefObj* o) {
    if (o != 0) {
        o->refCount--;
        if ((o->refCount & 0x7FFFFF) == 0)
            fn_800590E4(o);
    }
}

extern "C" {

/* Releases every element, zeroes the slots, empties the array and hands
 * `value` to fn_8005BA54 together with the array. */
void fn_80112580(RefOwner* self, igU32 value) {
    RefArray* list = self->list08;
    igS32 n = list->count08;
    for (igS32 i = 0; i < n; i++)
        releaseRef(list->items10[i]);
    for (igS32 i = 0; i < n; i++)
        list->items10[i] = 0;
    list->count08 = 0;
    fn_8005BA54(list, value);
}

/* Pops the last element and returns it; does nothing (returns 0) when the
 * array holds exactly one element. The element is released before it is
 * returned, as retail does. */
void* fn_80112640(RefOwner* self) {
    if (fn_80112710(self))
        return 0;
    RefArray* list = self->list08;
    igS32 last = list->count08 - 1;
    RefObj* item = list->items10[last];
    releaseRef(item);
    fn_800288A4(list, last);
    list->items10[list->count08] = 0;
    return item;
}

/* Returns the last element without removing it. */
void* fn_801126F4(RefOwner* self) {
    RefArray* list = self->list08;
    return list->items10[list->count08 - 1];
}

/* 1 when the array holds exactly one element. */
igU8 fn_80112710(RefOwner* self) {
    return fn_8011273C(self) == 1;
}

/* Element count of the array in self+8. */
igS32 fn_8011273C(RefOwner* self) {
    return self->list08->count08;
}

}
