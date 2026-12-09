//@ reference: fn_8008AA54
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" void* ${s2}(void*, int);
extern "C" void ${name}(void* self) {
    ${s1}(self);
    *(void**)((char*)self + 0x1C) = ${s2}((char*)self + 0xC, 1);
}
