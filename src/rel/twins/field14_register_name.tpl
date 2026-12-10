//@ reference: fn_1_241CE8
// registers the +0x14 field of the object under a class-name string, then
// re-registers the object and returns 1 when the arg reports empty (4 more
// copies).
#include "rel/twins.h"

extern "C" char ${s1}[];
extern "C" int ${s2}(void* arg, const char* str, s32 n);
extern "C" void ${s3}(void* self, void* arg);
extern "C" u8 ${s4}(void* arg);

extern "C" s32 ${name}(TwinField14* self, void* arg) {
    ${s2}(arg, ${s1}, self->f14);
    ${s3}(self, arg);
    return ${s4}(arg) ? 0 : 1;
}
