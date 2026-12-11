//@ reference: fn_1_3416C
// clears the byte at +28 (1 more copy).
#include "rel/twins.h"

extern "C" void ${name}(void* p) {
    *(u8*)((char*)p + 28) = 0;
}
