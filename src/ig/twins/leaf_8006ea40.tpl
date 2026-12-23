//@ reference: fn_8006EA40
#include "main/twins.h"
extern "C" int ${s1}(void*, void*);
extern "C" int ${name}(void* a, void* b, void* c) {
    return ${s1}(b, c);
}
