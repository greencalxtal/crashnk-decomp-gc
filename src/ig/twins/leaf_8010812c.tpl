//@ reference: fn_8010812C
#include "main/twins.h"
extern "C" void* ${name}(void* self) {
    return *(void**)(*(char**)((char*)self + 0x10) + 8);
}
