//@ reference: fn_80066E80
#include "main/twins.h"
extern "C" void* ${s1};
extern "C" void ${name}(void** a, char* b, void* c) {
    *(void**)((char*)b + 0x18) = c;
    *a = ${s1};
}
