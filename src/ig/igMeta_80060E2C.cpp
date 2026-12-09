// Engine unit .text 0x80060E2C..0x80060E38: clears the first word of an object.
#include "ig/ig_types.h"

extern "C" void fn_80060E2C(void* self) {
    *(igU32*)self = 0;
}
