// Dolphin SDK: DSPCheckInit. Equivalent: written from the retail asm of
// .text 0x80184BEC..0x80184BF4; not byte-matched.
// The flag is set by DSPInit (sdk_80184850.cpp), owned by that unit's data.
#include "dolphin/dsp.h"

extern "C" {

extern s32 lbl_80297940; // DSPInit done flag

BOOL DSPCheckInit(void)
{
    return lbl_80297940;
}

}
