//@ reference: fn_800FFC70
#include "main/twins.h"
extern "C" void ${s1}(void*, void*);
extern "C" int ${name}(void* a, void* b) {
    ${s1}(b, a);
    return 0;
}
