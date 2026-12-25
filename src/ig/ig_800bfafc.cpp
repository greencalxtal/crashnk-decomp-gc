// ig unit .text 0x800BFAFC-0x800BFB7C: fn_800BFAFC, creates a
// temporary 8-byte igObject, reads one engine-configured word and frees it.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_twins.h"

IG_CREATE3(fn_800BFAFC, 8, lbl_80209F78, lbl_80209EF8, lbl_80209CD8)
