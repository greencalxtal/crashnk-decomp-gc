// ig unit .text 0x800CBB7C-0x800CBBC0
// Engine unit (1 function): true for ids 0x10000..0x10002.
#include "ig/ig_types.h"

extern "C" igU8 fn_800CBB7C(igS32 id) {
    return (igU32)(id - 0x10000) <= 2;
}
