//@ reference: fn_1_21D24
// returns the float constant stored at ${s1}
#include "rel/twins.h"
extern "C" float ${s1};
extern "C" float ${name}() {
    return ${s1};
}
