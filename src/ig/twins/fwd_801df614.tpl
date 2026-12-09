//@ reference: fn_801DF614
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self) {
    ${s1}(*(void**)((char*)self + 0xa8));
}
