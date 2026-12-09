//@ reference: fn_8001CC74
// Store a value into an engine global.
#include "main/twins.h"
extern "C" void* ${s1};
extern "C" void ${name}(void* value) {
    ${s1} = value;
}
