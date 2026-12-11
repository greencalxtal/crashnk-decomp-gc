//@ reference: fn_1_138D58
// clears the byte at +8 (1 more copy).
#include "rel/twins.h"

extern "C" void ${name}(void* p) {
    *(u8*)((char*)p + 8) = 0;
}
