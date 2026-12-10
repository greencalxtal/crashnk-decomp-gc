//@ reference: fn_1_1C5148
// call an object, then clear one word of it (offset 0x24 here, 0xC in
// rel_1a0134).
#include "rel/twins.h"

extern "C" void ${s1}(void* object);

extern "C" void ${name}(s32* arg0) {
    ${s1}(arg0);
    arg0[9] = 0;
}
