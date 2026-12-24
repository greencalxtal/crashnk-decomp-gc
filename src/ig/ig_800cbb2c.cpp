// ig unit .text 0x800CBB2C-0x800CBB7C
// Engine unit (1 function): maps a small mode id to a slot code, -1 otherwise.
#include "ig/ig_types.h"

extern "C" igS32 fn_800CBB2C(igS32 mode) {
    switch (mode) {
    case 1: return 0;
    case 2: return 3;
    case 3: return 5;
    case 4: return 7;
    default: return -1;
    }
}
