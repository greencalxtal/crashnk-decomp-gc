// Engine unit .text 0x80056D64..0x80056D98: two-step object teardown.
#include "ig/ig_types.h"

extern "C" void fn_80056CA8(void* self, void* object);
extern "C" void fn_80056D98(void*);

// The object argument (r4) is passed through to fn_80056CA8.
extern "C" void fn_80056D64(void* self, void* object) {
    fn_80056CA8(self, object);
    fn_80056D98(self);
}
