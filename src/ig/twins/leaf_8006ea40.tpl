//@ reference: fn_8006EA40
#include "main/twins.h"
extern "C" void ${s1}(void*, void*);
extern "C" void ${name}(void* a, void* b, void* c) {
    ${s1}(b, c);
}
