//@ reference: fn_801CC6C8
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self) {
    ${s1}(*(void**)(*(char**)((char*)self + 0x1B74)));
}
