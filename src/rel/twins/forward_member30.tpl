//@ reference: fn_1_A5860
#include "rel/twins.h"
extern "C" int ${s1}(void* member, void* arg, void*, void*);
extern "C" int ${name}(TwinHolder30* self, void* arg, void* a2, void* a3) {
    return ${s1}(self->member, arg, a2, a3);
}
