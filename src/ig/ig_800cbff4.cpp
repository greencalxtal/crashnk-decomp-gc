// ig unit .text 0x800CBFF4-0x800CC054
// Engine unit (1 function): doubles the byte at +3 of each 4-byte record when
// mode == 7; a value with the top bit set is doubled as its complement.
#include "ig/ig_types.h"

extern "C" void fn_800CBFF4(igU8* rec, igS32 count, igS32 mode) {
    if (mode != 7)
        return;
    for (igS32 i = 0; i < count; i++, rec += 4) {
        igU8 b = rec[3];
        rec[3] = (igU8)((b & 0x80) ? ((0xFF - b) << 1) : (b << 1));
    }
}
