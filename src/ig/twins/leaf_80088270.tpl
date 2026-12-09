//@ reference: fn_80088270
#include "main/twins.h"
extern "C" void ${s1}();
extern "C" char ${s2}[];
extern "C" void ${s3}(void*);
extern "C" void ${name}() {
    ${s1}();
    ${s3}(${s2});
}
