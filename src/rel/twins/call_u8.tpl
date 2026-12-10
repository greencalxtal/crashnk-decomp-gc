//@ reference: fn_1_1E5264
// passes the byte argument on, zero-extended to a word
#include "rel/twins.h"
extern "C" void ${s1}(void*, u32);
extern "C" void ${name}(void* self, u8 x) {
    ${s1}(self, x);
}
