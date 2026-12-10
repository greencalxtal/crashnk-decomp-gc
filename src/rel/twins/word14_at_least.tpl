//@ reference: fn_1_775D4
// unsigned compare of the word at +0x14 against the argument, returned as a
// bool (7 more copies).
#include "rel/twins.h"

struct ${name}_obj {
    u8 pad[0x14];
    u32 f14;            // 0x14
};

extern "C" bool ${name}(${name}_obj* self, u32 arg) {
    return arg >= self->f14;
}
