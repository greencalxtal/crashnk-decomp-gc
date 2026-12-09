// Engine unit .text 0x80055B1C..0x80055B50: two-step object teardown.
#include "ig/ig_types.h"

extern "C" void fn_80058A68();
extern "C" void fn_80054C0C(void*);

extern "C" void fn_80055B1C(void* self) {
    fn_80058A68();
    fn_80054C0C(self);
}
