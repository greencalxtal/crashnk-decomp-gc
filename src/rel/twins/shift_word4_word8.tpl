//@ reference: fn_1_A814
// copies the word at +4 to +0xC, then the word at +8 to +4 (words copied untyped).
#include "rel/twins.h"
extern "C" void ${name}(void* self) {
    u32* w = (u32*)self;
    w[3] = w[1];
    w[1] = w[2];
}
