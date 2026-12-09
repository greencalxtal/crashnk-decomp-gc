// Engine unit .text 0x80055740..0x80055750: predicate on a byte flag.
#include "ig/ig_types.h"

extern "C" igS32 fn_80055740(void* self) {
    return -(igS32)(*(igU8*)((char*)self + 0x26) == 0);
}
