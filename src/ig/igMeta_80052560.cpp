// Engine unit .text 0x80052560..0x8005256C: setter of an engine global.
#include "ig/ig_types.h"

extern "C" igU32 lbl_802329E4;

extern "C" void fn_80052560(igU32 value) {
    lbl_802329E4 = value;
}
