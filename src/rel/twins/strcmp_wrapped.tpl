//@ reference: fn_1_214888
// compares the string at +0x8 of the wrapped object with the second pointer
#include "rel/twins.h"
extern "C" s32 ${s1}(const char* a, const char* b);
extern "C" s32 ${name}(const TwinWrapStr8* b, const TwinChars* c) {
    return ${s1}(b->f0->str, c->f0);
}
