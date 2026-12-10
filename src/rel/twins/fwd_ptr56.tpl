//@ reference: fn_1_80004
// forwards the pointer at +0x38 to ${s1}.
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${name}(const void* self) {
    ${s1}(*(void**)((char*)self + 56));
}
