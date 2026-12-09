//@ reference: fn_8003E310
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" void* ${s2};
extern "C" void ${name}(void* a, char* b) {
    ${s1}(b + 0x38);
    *(void**)a = ${s2};
}
