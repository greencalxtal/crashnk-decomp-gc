// ig unit .text 0x800D4904-0x800D496C
// Instance factory: allocates a 0x28-byte object, sets its vtable to
// lbl_802105C8, and returns the engine-global slot read back from it.
#include "ig/ig_twins.h"

IG_CREATE1(fn_800D4904, 0x28, lbl_802105C8)
