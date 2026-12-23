//@ reference: fn_1_2AAEB4
// calls ${s1} with self, the pointer at +0x4 and 0xD
#include "rel/twins.h"
extern "C" int ${s1}(void* self, void* p, s32 n);
extern "C" int ${name}(TwinObj4Ptr* s) {
    return ${s1}(s, s->p, 0xD);
}
