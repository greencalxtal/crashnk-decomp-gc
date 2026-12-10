//@ reference: fn_1_77924
// constructs the 8-byte sub-object at +4, installs its vtable at +4 (the
// table + 8) and another one at +0xC, clears the flag byte at +0x10 and
// returns self (3 more copies).
#include "rel/twins.h"

extern "C" void ${s1}(void*);
extern "C" char ${s2}[];

extern "C" TwinInitSubVtable* ${name}(TwinInitSubVtable* self, void* a) {
    self->p0 = a;
    ${s1}(&self->sub);
    void* v = (void*)${s2};
    self->pC = v;
    self->sub.vptr = (void*)((char*)v + 8);
    self->f10 = 0;
    return self;
}
