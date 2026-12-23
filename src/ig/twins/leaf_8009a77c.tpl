//@ reference: fn_8009A77C
#include "main/twins.h"
extern "C" int ${s1}(void*, void*, unsigned char);
extern "C" int ${name}(void* self, void* a) {
    return ${s1}(a, *(void**)((char*)self + 0x10), *(unsigned char*)((char*)self + 0xC));
}
