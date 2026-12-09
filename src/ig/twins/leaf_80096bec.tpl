//@ reference: fn_80096BEC
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${s2}(void*, short);
extern "C" void ${name}(void* self) {
    ${s1}(self);
    ${s2}(self, (short)*(int*)((char*)self + 0x4C));
}
