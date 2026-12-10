//@ reference: fn_1_2131C8
// Container trim helper: release the elements beyond the used count, with
// 0x17c-byte elements.
#include "ig/ig_twins.h"
extern "C" void ${s1}(void*, igS32, igS32);
extern "C" void ${name}(igContainer* self) {
    if (self->_0C > self->_08)
        ${s1}(self, self->_08, 0x17c);
}
