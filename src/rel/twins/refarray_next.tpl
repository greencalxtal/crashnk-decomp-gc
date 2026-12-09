//@ reference: fn_1_1AB2B8
// next element of a reference-counted pointer array: the element at the
// cursor, or, once the cursor is at the end, the first element nobody else
// references
#include "rel/twins.h"
extern "C" void ${s1}(TwinRefObj* obj);
static inline void ${name}_release(TwinRefObj* p) {
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) {
            ${s1}(p);
        }
    }
}
static inline void ${name}_assign(TwinRefObj** out, TwinRefObj* p) {
    if (p != 0) {
        p->refs++;
    }
    ${name}_release(*out);
    *out = p;
}
extern "C" void ${name}(TwinRefArray* self, TwinRefObj** out) {
    ${name}_release(*out);
    *out = 0;
    if (self->f4 < self->count) {
        ${name}_assign(out, self->items[self->f4++]);
    } else {
        for (int i = 0; i < self->count; i++) {
            TwinRefObj* o = self->items[i];
            if (((int)o->refs & 0x7FFFFF) == 1) {
                ${name}_assign(out, o);
                break;
            }
        }
    }
}
