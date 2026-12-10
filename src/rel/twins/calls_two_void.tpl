//@ reference: fn_1_12C1C
// calls two functions in sequence, no arguments and no return value
#include "rel/twins.h"
extern "C" void ${s1}();
extern "C" void ${s2}();
extern "C" void ${name}() {
    ${s1}();
    ${s2}();
}
