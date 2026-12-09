//@ reference: fn_1_A5860
#include "rel/twins.h"
extern "C" void ${s1}(void* member, void* arg);
extern "C" void ${name}(TwinHolder30* self, void* arg) {
    ${s1}(self->member, arg);
}
