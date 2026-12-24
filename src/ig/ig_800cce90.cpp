// ig unit .text 0x800CCE90-0x800CCF70
// Engine unit (1 function): maps a mode id to a slot code; unknown ids are
// checked with fn_800CBBC0 (nonzero gives -1, zero gives the id back).
#include "ig/ig_types.h"

extern "C" igU8 fn_800CBBC0(igS32 id);

extern "C" igS32 fn_800CCE90(igS32 mode) {
    switch (mode) {
    case 0x2: return 3;
    case 0x4: return 5;
    case 0x6: case 0x8: case 0x9: case 0xB: case 0xC: return 7;
    case 0xA: return 5;
    case 0x10001: return 0x10000;
    default:
        return fn_800CBBC0(mode) ? -1 : mode;
    }
}
