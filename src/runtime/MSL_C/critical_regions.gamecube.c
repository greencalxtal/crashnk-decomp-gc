// critical_regions.gamecube.c: Metrowerks MSL C library unit transferred from doldecomp/mkdd
// libs/PowerPC_EABI_Support (CC0 1.0).
// retail .text 0x80077CE8-0x80077CF4 (three 4-byte stubs); __init_critical_regions is absent from the retail image.
// Listed in reverse retail address order: -inline auto,deferred emits last-to-first.

#include "types.h"
#include "PowerPC_EABI_Support/MSL_C/MSL_Common/critical_regions.h"

void __kill_critical_regions(void) { return; }

void __begin_critical_region(int region) { return; }

void __end_critical_region(int region) { return; }
