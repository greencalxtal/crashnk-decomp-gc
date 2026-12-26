//@ reference: fn_1_1E0C0
// constructor storing an argument, a base vtable, a cleared word, the derived
// vtable over it and a byte flag (1 more copy).
#include "rel/twins.h"

struct ${name}_obj {
    u32 f0;             // 0x00
    void* f4;           // 0x04
    u32 f8;             // 0x08
    u8 pad[4];          // 0x0C
    u8 b10;             // 0x10
};

extern "C" void* ${s1}[];
extern "C" void* ${s2}[];

extern "C" void* ${name}(${name}_obj* self, u32 arg) {
    self->f0 = arg;
    self->f4 = ${s1};
    self->f8 = 0;
    self->f4 = ${s2};
    self->b10 = 1;
    return self;
}
