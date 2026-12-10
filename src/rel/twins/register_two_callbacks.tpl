//@ reference: fn_1_4A448
// registers two callbacks with their tables through fn_1_1A0970
#include "rel/twins.h"
extern "C" void ${s1}();
extern "C" void ${s4}();
extern "C" u8 ${s2}[];
extern "C" u8 ${s5}[];
extern "C" void fn_1_1A0970(void (*callback)(), void* table);
extern "C" void ${name}() {
    fn_1_1A0970(${s1}, ${s2});
    fn_1_1A0970(${s4}, ${s5});
}
