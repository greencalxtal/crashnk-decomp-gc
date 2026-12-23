//@ reference: TRKTerminateNub
#include "main/twins.h"
extern "C" void ${s1}(void*);
extern "C" int ${name}(void* a0) {
    ${s1}(a0);
    return 0;
}
