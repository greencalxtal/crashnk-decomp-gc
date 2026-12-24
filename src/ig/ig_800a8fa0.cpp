// Engine unit .text 0x800A8FA0-0x800A9014: clears the 16-float table at
// lbl_80239A30 to 0.0f after a call to fn_800A66FC on lbl_802399F0.
// Reconstructed from the retail disassembly; both call arguments traced in the asm.
// Flags: cflags_engine (GC/2.7).

#include "ig/ig_types.h"

typedef igF32 f32;
typedef igU8 u8;

extern "C" {
extern u8 lbl_802399F0[];      // 0x40-byte block passed to fn_800A66FC
extern f32 lbl_80239A30[16];   // 16-float table, zeroed below
extern f32 lbl_801E700C;       // 0.0f
void fn_800A66FC(void* p);
}

extern "C" void fn_800A8FA0(void) {
    fn_800A66FC(lbl_802399F0);
    f32 zero = lbl_801E700C;
    lbl_80239A30[0] = zero;
    lbl_80239A30[1] = zero;
    lbl_80239A30[2] = zero;
    lbl_80239A30[3] = zero;
    lbl_80239A30[4] = zero;
    lbl_80239A30[5] = zero;
    lbl_80239A30[6] = zero;
    lbl_80239A30[7] = zero;
    lbl_80239A30[8] = zero;
    lbl_80239A30[9] = zero;
    lbl_80239A30[10] = zero;
    lbl_80239A30[11] = zero;
    lbl_80239A30[12] = zero;
    lbl_80239A30[13] = zero;
    lbl_80239A30[14] = zero;
    lbl_80239A30[15] = zero;
}

// fn_800A8FA0 is a static initializer: its .ctors word (0x801E613C) must exist
// or the DOL hash breaks; mwcc only emits that word for a static object.
#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_800A8FA0;
#pragma force_active off
