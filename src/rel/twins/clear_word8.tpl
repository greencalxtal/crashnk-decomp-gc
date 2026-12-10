//@ reference: fn_1_26140
// clears the word at +8.
#include "rel/twins.h"
extern "C" void ${name}(void* self) {
    *(s32*)((char*)self + 8) = 0;
}
