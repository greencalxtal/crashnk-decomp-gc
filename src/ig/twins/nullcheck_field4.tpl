//@ reference: fn_801AE61C
// Null check, then load a pointer at +4.
#include "main/twins.h"
extern "C" void* ${name}(void* p) {
    if (p == 0)
        return 0;
    return *(void**)((char*)p + 4);
}
