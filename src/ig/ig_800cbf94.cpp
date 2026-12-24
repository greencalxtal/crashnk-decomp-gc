// ig unit .text 0x800CBF94-0x800CBFAC
// Engine unit (1 function): compares against 0x8000.
#include "ig/ig_types.h"

extern "C" igS32 fn_800CBF94(igS32 id) {
    return id == 0x8000;
}
