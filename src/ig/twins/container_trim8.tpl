//@ reference: fn_800254AC
// Container trim helper with 8-byte elements.
#include "ig/ig_twins.h"
extern "C" void ${s1}(void*, igS32, igS32);
extern "C" void ${name}(igContainer* self) {
    if (self->_0C > self->_08)
        ${s1}(self, self->_08, 8);
}
