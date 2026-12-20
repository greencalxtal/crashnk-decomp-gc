// REL unit .text 0x129E0..0x12A3C (from tu_0129e0): static initializer.
// Writes the three float limits (epsilon, max, min) into lbl_1_bss_3D30+0x380..0x388
// and calls fn_800A66FC on lbl_1_bss_3D30+0x8F0. The .ctors word is emitted by the
// unit's own ctor_ref (same pattern as rel_19858c.cpp).
#include "fake_tgmath.h"

extern "C" {
extern char lbl_1_bss_3D30[];
extern int __float_epsilon[];
extern int __float_max[];
extern int __float_min[];
void fn_800A66FC(void*);
void fn_1_129E0();
}

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_1_129E0;
#pragma force_active off

extern "C" void fn_1_129E0() {
    char* b = lbl_1_bss_3D30;
    *(float*)(b + 0x380) = *(float*)__float_epsilon;
    *(float*)(b + 0x384) = *(float*)__float_max;
    *(float*)(b + 0x388) = *(float*)__float_min;
    fn_800A66FC(b + 0x8F0);
}
