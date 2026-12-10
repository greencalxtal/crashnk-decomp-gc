//@ reference: fn_1_1CD960
// clears the word at +0x20.
#include "rel/twins.h"
extern "C" void ${name}(void* self) {
    *(s32*)((char*)self + 0x20) = 0;
}
