//@ reference: fn_80096BC4
#include "main/twins.h"
extern "C" int ${s1}(void*, short);
extern "C" int ${name}(void* self, short v) {{
    *(int*)((char*)self + 0x4c) = v;
    return ${s1}(self, v);
}}
