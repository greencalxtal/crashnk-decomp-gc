//@ reference: fn_1_CA924
// calls ${s1} on the object, stores ${s2} and then ${s3} at +4 and returns
// the object
#include "rel/twins.h"
extern "C" void ${s1}(void*, void*, void*);
extern "C" char ${s2};
extern "C" char ${s3};
extern "C" void* ${name}(void* arg0, void* a1, void* a2) {
    ${s1}(arg0, a1, a2);
    *(void**)((char*)arg0 + 4) = &${s2};
    *(void**)((char*)arg0 + 4) = &${s3};
    return arg0;
}
