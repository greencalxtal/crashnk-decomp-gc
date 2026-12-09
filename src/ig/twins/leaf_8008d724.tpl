//@ reference: fn_8008D724
#include "main/twins.h"
extern "C" void ${name}(void* self, void* unused, void* b, void* c) {
    *(void**)((char*)self + 0x14) = c;
    *(void**)((char*)self + 0x10) = b;
}
