//@ reference: fn_80098248
#include "main/twins.h"
extern "C" int ${s1}(void*, short);
extern "C" int ${name}(void* self, short v) {{
    *(int*)((char*)self + 0x10) = v;
    return ${s1}(self, v);
}}
