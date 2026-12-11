//@ reference: fn_1_12FA68
// registers one callback with its table through the registration helper
#include "rel/twins.h"
extern "C" void ${s1}();
extern "C" u8 ${s2}[];
extern "C" void ${s3}(void (*callback)(), void* table);
extern "C" void ${name}() {
    ${s3}(${s1}, ${s2});
}
