//@ reference: fn_8006EA1C
#include "main/twins.h"
extern "C" int ${s1}(void*);
extern "C" int ${name}(void* a, void* b) {
    return ${s1}(b);
}
