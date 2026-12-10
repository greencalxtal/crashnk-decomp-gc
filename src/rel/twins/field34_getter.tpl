//@ reference: fn_1_7D48C
// accessor of the word at +0x34 (11 more copies).
#include "rel/twins.h"

struct ${name}_obj {
    u8 pad[0x34];
    u32 f34;            // 0x34
};

extern "C" u32 ${name}(${name}_obj* self) {
    return self->f34;
}
