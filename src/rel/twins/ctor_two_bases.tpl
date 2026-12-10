//@ reference: fn_1_2456D4
// constructor of a large object: runs the first base constructor, installs the
// class vtable at +0, runs the second base constructor, stores the argument at
// +0xF0, clears +0xF4 and bumps the global instance counter (2 more copies).
#include "rel/twins.h"
struct ${name}_obj {
    void* vt;           // 0x00
    u8 pad[0xEC];       // 0x04
    u32 fF0;            // 0xF0
    u32 fF4;            // 0xF4
};
extern void* ${s2}[];
extern u32 ${s4};
extern "C" void ${s1}(${name}_obj*);
extern "C" void ${s3}(${name}_obj*);
extern "C" ${name}_obj* ${name}(${name}_obj* self, u32 arg) {
    ${s1}(self);
    *(void**)self = ${s2};
    ${s3}(self);
    self->fF0 = arg;
    self->fF4 = 0;
    ${s4}++;
    return self;
}
