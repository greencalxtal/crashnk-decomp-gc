//@ reference: fn_801D0130
#include "main/twins.h"
extern "C" int ${s1}(void*, unsigned long);
extern "C" int ${name}(void* a) {{
    return ${s1}(a, 0xff000d0b);
}}
