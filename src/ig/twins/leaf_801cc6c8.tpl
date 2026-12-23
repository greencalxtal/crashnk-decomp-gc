//@ reference: fn_801CC6C8
#include "main/twins.h"
extern "C" int ${s1}(void*);
extern "C" int ${name}(void* self) {
    return ${s1}(*(void**)(*(char**)((char*)self + 0x1B74)));
}
