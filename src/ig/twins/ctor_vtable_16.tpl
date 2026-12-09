//@ reference: fn_800609C8
// Constructor: base constructor, own vtable, class index at +0x14.
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" char ${s2}[];
extern "C" void* ${name}(void* self) {
    ${s1}(self);
    *(void**)self = ${s2};
    *(u16*)((char*)self + 0x14) = 4;
    return self;
}
