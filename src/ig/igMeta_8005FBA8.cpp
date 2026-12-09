// Engine unit .text 0x8005FBA8..0x8005FBB8: getter of an engine global.
#include "ig/ig_types.h"

extern "C" void* lbl_80233908;

extern "C" void* fn_8005FBA8() {
    return lbl_80233908;
}
