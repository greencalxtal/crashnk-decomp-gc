//@ reference: fn_1_2A2D8
// clears the byte at +0xC.
#include "rel/twins.h"
extern "C" void ${name}(void* self) {
    *(u8*)((char*)self + 12) = 0;
}
