// Engine unit .text 0x80055908..0x80055934: negates a byte predicate.
#include "ig/ig_types.h"

extern "C" igU8 fn_800557E8();

extern "C" igU8 fn_80055908() {
    return !(igU8)fn_800557E8();
}
