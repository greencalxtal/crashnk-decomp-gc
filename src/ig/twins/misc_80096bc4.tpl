//@ reference: fn_80096BC4
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self, short v) {{
    *(int*)((char*)self + 0x4c) = v;
    ${s1}(self);
}}
