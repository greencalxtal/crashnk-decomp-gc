//@ reference: fn_1_196A80
// Container trim helper: release the elements beyond the used count, with
// 32-byte elements (the 4-byte shape is container_trim).
#include "ig/ig_twins.h"
extern "C" void ${s1}(void*, igS32, igS32);
extern "C" void ${name}(igContainer* self) {
    if (self->_0C > self->_08)
        ${s1}(self, self->_08, 32);
}
