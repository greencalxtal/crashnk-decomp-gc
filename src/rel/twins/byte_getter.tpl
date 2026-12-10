//@ reference: fn_1_2384
// returns the byte stored at ${s1}
#include "rel/twins.h"
extern "C" char ${s1};
extern "C" int ${name}() {
    return *(unsigned char*)&${s1};
}
