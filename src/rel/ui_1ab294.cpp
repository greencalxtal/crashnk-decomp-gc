// REL unit .text 0x1AB294..0x1AB3F0: a smart pointer copy (reference count in
// the low 23 bits at +4) and the "next free element" lookup of a pointer
// array (count at +0, cursor at +4, items at +0xC): hands out the element at
// the cursor, or, once the cursor is at the end, the first element nobody else
// references. 20 and 22 copies in the REL (src/rel/twins/refptr_copy.tpl,
// refarray_next.tpl). Names are placeholders.
//
// Flags (cflags_rel, GC/2.7):
//     -O4 -inline auto -fp hardware -Cpp_exceptions off -RTTI off
//     -fp_contract on -str reuse -enum int -proc gekko -nodefaults
//     -align powerpc -sdata 0 -sdata2 0 -lang c++

#include "rel/twins.h"

extern "C" void fn_800590E4(TwinRefObj* obj);

static inline void release(TwinRefObj* p) {
    if (p != 0) {
        p->refs--;
        if ((p->refs & 0x7FFFFF) == 0) {
            fn_800590E4(p);
        }
    }
}

static inline void assign(TwinRefObj** out, TwinRefObj* p) {
    if (p != 0) {
        p->refs++;
    }
    release(*out);
    *out = p;
}

extern "C" TwinRefObj*& fn_1_1AB294(TwinRefObj** dst, TwinRefObj** src) {
    *dst = *src;
    if (*dst != 0) {
        (*dst)->refs++;
    }
    return *dst;
}

extern "C" void fn_1_1AB2B8(TwinRefArray* self, TwinRefObj** out) {
    release(*out);
    *out = 0;
    if (self->f4 < self->count) {
        assign(out, self->items[self->f4++]);
    } else {
        for (int i = 0; i < self->count; i++) {
            TwinRefObj* o = self->items[i];
            if (((int)o->refs & 0x7FFFFF) == 1) {
                assign(out, o);
                break;
            }
        }
    }
}
