//@ reference: fn_8004D044
#include "main/twins.h"
extern "C" void* ${s1}();
extern "C" void* ${s2}(void*);
extern "C" void* ${s3};
extern "C" void ${name}() {
    ${s3} = ${s2}(${s1}()); // r3 flows from one call to the next
}
