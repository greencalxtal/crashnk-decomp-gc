// Engine unit .text 0x8005A8B4..0x8005A8D8: forwards the object's +4 byte to
// the context lookup (1 function).
#include "ig/ig_object.h"

extern "C" void* fn_8004E544(igU8 value);

extern "C" void* fn_8005A8B4(void* self) {
    igU8 value = *(igU8*)((char*)self + 4);
    return fn_8004E544(value);
}
