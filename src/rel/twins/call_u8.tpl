//@ reference: fn_1_1E5264
// passes the byte argument on, zero-extended to a word
#include "rel/twins.h"
extern "C" int ${s1}(void*, u32);
extern "C" int ${name}(void* self, u8 x) {
    return ${s1}(self, x);
}
