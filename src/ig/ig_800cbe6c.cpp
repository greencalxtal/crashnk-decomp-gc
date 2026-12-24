// ig unit .text 0x800CBE6C-0x800CBF94
// Engine unit (1 function): true for a fixed set of mode ids.
#include "ig/ig_types.h"

extern "C" igU8 fn_800CBE6C(igS32 mode) {
    switch (mode) {
    case 1: case 2: case 3: case 6: case 7: case 8: case 9:
    case 0xB: case 0xC: case 0x15: case 0x18: case 0x19:
        return 1;
    default:
        return 0;
    }
}
