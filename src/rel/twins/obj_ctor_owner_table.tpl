//@ reference: fn_1_A01A8
// small constructor: stores the owner and a data table address, clears three
// words (1 more copy).
#include "rel/twins.h"

struct ${name}_obj {
    void* owner;   // 0x00
    void* table;   // 0x04
    u32 a;         // 0x08
    u32 b;         // 0x0C
    u32 c;         // 0x10
};

extern "C" char ${s1}[];

extern "C" void* ${name}(${name}_obj* self, void* owner) {
    self->owner = owner;
    self->table = ${s1};
    self->a = 0;
    self->b = 0;
    self->c = 0;
    return self;
}
