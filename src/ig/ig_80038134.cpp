// ig unit .text 0x80038134-0x80038170: call helper, reset two fields.
#include "ig/ig_object.h"

extern "C" void fn_8002A5B8(void*);

extern "C" void fn_80038134(void* self) {
    fn_8002A5B8(self);
    *(igS32*)((char*)self + 0x10) = 2;
    *(igS32*)((char*)self + 0x14) = 0;
}
