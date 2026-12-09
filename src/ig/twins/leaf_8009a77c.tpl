//@ reference: fn_8009A77C
#include "main/twins.h"
extern "C" void ${s1}(void*, void*, unsigned char);
extern "C" void ${name}(void* self, void* a) {
    ${s1}(a, *(void**)((char*)self + 0x10), *(unsigned char*)((char*)self + 0xC));
}
