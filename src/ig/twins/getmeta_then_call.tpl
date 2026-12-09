//@ reference: fn_801433F8
// Lazy meta accessor followed by a call that takes the object and the slot.
#include "main/twins.h"
extern "C" TwinMetaObject* ${s1};
extern "C" void ${s2}();
extern "C" void ${s3}(void*, void*);
extern "C" void ${name}(void* unused, void* self) {
    if (${s1} == 0 || !(${s1}->_24 & 4))
        ${s2}();
    ${s3}(self, ${s1});
}
