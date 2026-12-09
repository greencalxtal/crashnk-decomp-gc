// Engine unit .text 0x8005894C..0x8005895C: igObject base constructor.
#include "ig/ig_types.h"

extern "C" char lbl_801FA810[];

extern "C" void __ct__8igObjectFv(void* self) {
    *(void**)self = lbl_801FA810;
}
