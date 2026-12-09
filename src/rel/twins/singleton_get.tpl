//@ reference: fn_1_17A7A0
// singleton accessor: creates the instance (from the class's getMetaObject
// function) unless the global holds one whose state word has bit 2 set
#include "rel/twins.h"
extern TwinSingleton* ${s1};
extern "C" void ${s2}();
extern "C" void ${s3}(void (*meta)());
extern "C" TwinSingleton* ${name}() {
    if (${s1} == 0 || (${s1}->state & 4) == 0) {
        ${s3}(${s2});
    }
    return ${s1};
}
