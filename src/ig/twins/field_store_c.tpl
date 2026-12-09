//@ reference: fn_8001F758
// Setter: store a value at +0xC of the object.
#include "main/twins.h"
extern "C" void ${name}(void* self, void* value) {
    *(void**)((char*)self + 0xC) = value;
}
