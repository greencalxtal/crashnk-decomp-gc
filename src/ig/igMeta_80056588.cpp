// Engine unit .text 0x80056588..0x800565AC: registers a field of an object.
#include "ig/ig_types.h"

extern "C" void fn_80046340(void* list, void* field);

extern "C" void fn_80056588(void* self, void* field) {
    fn_80046340(*(void**)((char*)self + 0x28), field);
}
