//@ reference: fn_8009DEAC
#include "main/twins.h"
extern "C" void* ${name}(void* self, int i) {
    return ((void**)*(void**)((char*)self + 8))[i];
}
