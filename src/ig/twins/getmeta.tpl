//@ reference: fn_8001C69C
// lazy meta object accessor: registers the class when its slot is empty or
// not flagged as registered (the IG_GETMETA shape of include/ig/ig_twins.h)
#include "main/twins.h"
extern "C" TwinMetaObject* ${s1};
extern "C" void ${s2}();
extern "C" TwinMetaObject* ${name}() {
    if (${s1} == 0 || !(${s1}->_24 & 4))
        ${s2}();
    return ${s1};
}
