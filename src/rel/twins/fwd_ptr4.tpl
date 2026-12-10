//@ reference: fn_1_801E8
// forwards the pointer at +4 to ${s1}.
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(const void* self) {
    ${s1}(*(void**)((char*)self + 4));
}
