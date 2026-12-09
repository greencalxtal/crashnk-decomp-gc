//@ reference: fn_800A353C
#include "main/twins.h"
struct TrimC { char _00[8]; int _08; int _0C; };
extern "C" void ${s1}(void*, int, int);
extern "C" void ${name}(TrimC* self) {
    if (self->_0C > self->_08)
        ${s1}(self, self->_08, 0x40);
}
