// Engine unit .text 0x80056D64..0x80056D98: two-step object teardown.
#include "ig/ig_types.h"

extern "C" void fn_80056CA8();
extern "C" void fn_80056D98(void*);

extern "C" void fn_80056D64(void* self) {
    fn_80056CA8();
    fn_80056D98(self);
}
