// ig unit .text 0x800CBC88-0x800CBCA0
// Engine unit (1 function): compares against 0x10001.
#include "ig/ig_types.h"

extern "C" igS32 fn_800CBC88(igS32 id) {
    return id == 0x10001;
}
