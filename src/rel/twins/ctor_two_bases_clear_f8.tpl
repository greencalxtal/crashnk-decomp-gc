//@ reference: fn_1_2451D8
// constructor of a large object: runs the first base constructor, installs the
// class vtable at +0, runs the second base constructor, stores the argument at
// +0xF0, clears +0xF4 and +0xF8 and bumps the global instance counter.
#include "rel/twins.h"
struct TwinObj_2451D8 {
    void* vt;           // 0x00
    u8 pad[0xEC];       // 0x04
    u32 fF0;            // 0xF0
    u32 fF4;            // 0xF4
    u32 fF8;            // 0xF8
};
extern void* ${s2}[];
extern u32 ${s4};
extern "C" void ${s1}(TwinObj_2451D8*);
extern "C" void ${s3}(TwinObj_2451D8*);
extern "C" TwinObj_2451D8* ${name}(TwinObj_2451D8* self, u32 arg) {
    ${s1}(self);
    *(void**)self = ${s2};
    ${s3}(self);
    self->fF0 = arg;
    self->fF4 = 0;
    self->fF8 = 0;
    ${s4}++;
    return self;
}
