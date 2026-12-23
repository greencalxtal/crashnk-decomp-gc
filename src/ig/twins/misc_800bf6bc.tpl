//@ reference: fn_800BF6BC
#include "main/twins.h"
extern "C" void ${s1}(void*, void*, void*);
extern "C" void ${name}(void* a, void* b, void* a2) {{
    if (a != b)
        ${s1}(a, b, a2);
}}
