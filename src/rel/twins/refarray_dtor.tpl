//@ reference: fn_1_1B21D0
// destructor of a reference-counted pointer array: releases every element,
// frees the item buffer, deletes self when flags > 0
#include "rel/twins.h"
extern "C" void* ${s1}[];
extern "C" void ${s2}(TwinRefObj* obj);
extern "C" void ${s3}(void* ptr);
extern "C" void ${s4}(void* ptr);
extern "C" TwinRefArray* ${name}(TwinRefArray* self, short flags) {
    if (self != 0) {
        self->vtable = ${s1};
        for (int i = 0; i < self->count; i++) {
            TwinRefObj** items = self->items;
            TwinRefObj* o = items[i];
            if (o != 0) {
                o->refs--;
                if ((o->refs & 0x7FFFFF) == 0) {
                    ${s2}(o);
                }
            }
            items[i] = 0;
        }
        if (self->items != 0) {
            ${s3}(self->items);
        }
        if (flags > 0) {
            ${s4}(self);
        }
    }
    return self;
}
