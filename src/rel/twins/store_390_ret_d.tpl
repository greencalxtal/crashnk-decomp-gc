//@ reference: fn_1_13C23C
// stores 7 at +0x390 of the object and returns 0xD
#include "rel/twins.h"
extern "C" int ${name}(void* arg0) {
    *(int*)((char*)arg0 + 0x390) = 7;
    return 0xd;
}
