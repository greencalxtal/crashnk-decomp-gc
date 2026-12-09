//@ reference: fn_80036E50
#include "main/twins.h"
extern "C" void ${s1}();
extern "C" void* ${name}(void* self, int v) {
    if (self && (short)v > 0)
        ${s1}();
    return self;
}
