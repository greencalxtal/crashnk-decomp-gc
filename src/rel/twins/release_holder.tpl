//@ reference: fn_1_198E6C
// destructor of a reference-counted holder: releases the pointer at +0 and
// deletes self when flags > 0
#include "rel/twins.h"
extern "C" void ${s1}(TwinRefObj* o);
extern "C" void ${s2}(void* p);
extern "C" void* ${name}(void* self, short flags) {
    if (self != 0) {
        TwinRefObj* o = *(TwinRefObj**)self;
        if (o != 0) {
            o->refs--;
            if ((o->refs & 0x7FFFFF) == 0) {
                ${s1}(o);
            }
        }
        if (flags > 0) {
            ${s2}(self);
        }
    }
    return self;
}
