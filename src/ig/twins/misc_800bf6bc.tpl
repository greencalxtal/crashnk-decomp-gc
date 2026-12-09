//@ reference: fn_800BF6BC
#include "main/twins.h"
extern "C" void ${s1}();
extern "C" void ${name}(void* a, void* b) {{
    if (a != b)
        ${s1}();
}}
