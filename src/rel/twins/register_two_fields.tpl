//@ reference: fn_1_6DC50
// registers two named fields on the object argument and returns 1
// (2 more copies).
#include "rel/twins.h"

extern "C" int ${s2}(void* self, void* name, int arg);

extern "C" void* ${s1};
extern "C" void* ${s3};

extern "C" int ${name}(void* self, void* arg) {
    ${s2}(arg, &${s1}, 0);
    ${s2}(arg, &${s3}, 1);
    return 1;
}
