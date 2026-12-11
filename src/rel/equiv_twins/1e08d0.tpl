//@ group: fn_1_1E08D0
//@ reference: fn_1_1E08D0
// 60 B, 4 copies. Static initializer: zeroes the bss word of the object, then
// registers it (register_global_object(object, dtor, registration node)).
#include "rel/twins.h"

extern "C" {
extern void ${s1}();
extern char ${s2};
extern u32 ${s3};
extern void ${s4}(void* object, void (*dtor)(), void* node);
}

extern "C" void ${name}() {
    ${s3} = 0;
    ${s4}(&${s3}, ${s1}, &${s2});
}
