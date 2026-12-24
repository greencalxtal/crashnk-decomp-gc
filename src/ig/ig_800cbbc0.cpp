// ig unit .text 0x800CBBC0-0x800CBC88
// Engine unit (1 function): true for id 0x10001 or one of a fixed id set.
#include "ig/ig_types.h"

extern "C" igS32 fn_800CBC88(igS32 id);

extern "C" igS32 fn_800CBBC0(igS32 id) {
    if ((igU8)fn_800CBC88(id))
        return 1;
    switch (id) {
    case 0x2: case 0x4: case 0x6: case 0x8: case 0x9: case 0xA: case 0xB:
    case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x15: case 0x16:
    case 0x19: case 0x22:
        return 1;
    default:
        return 0;
    }
}
