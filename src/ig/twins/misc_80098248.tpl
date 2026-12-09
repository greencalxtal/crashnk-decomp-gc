//@ reference: fn_80098248
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(void* self, short v) {{
    *(int*)((char*)self + 0x10) = v;
    ${s1}(self);
}}
