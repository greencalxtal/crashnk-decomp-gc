//@ reference: fn_1_20A68
// sets the byte at +0x7200 (2 more copies).
#include "rel/twins.h"

extern "C" void ${name}(char* self) {
    *(char*)(self + 0x7200) = 1;
}
