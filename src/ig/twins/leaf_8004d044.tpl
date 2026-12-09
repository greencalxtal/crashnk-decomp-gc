//@ reference: fn_8004D044
#include "main/twins.h"
extern "C" void ${s1}();
extern "C" void* ${s2}();
extern "C" void* ${s3};
extern "C" void ${name}() {
    ${s1}();
    ${s3} = ${s2}();
}
