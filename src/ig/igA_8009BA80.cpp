// Engine unit .text 0x8009BA80..0x8009BAD0: static initializer of a global
// reference-counted object (1 function), the same shape as the fn_8008D9E8
// unit. Reconstructed from the retail disassembly. Flags: cflags_engine.

#include "ig/ig_object.h"

extern "C" {
extern igObject* lbl_80239794;
extern void* lbl_80239788;
void fn_8008DA38(igObject*);
void __register_global_object(void*, void*, void*);
}

extern "C" void fn_8009BA80();

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_8009BA80;
#pragma force_active off

extern "C" void fn_8009BA80() {
    lbl_80239794 = 0;
    __register_global_object(&lbl_80239794, (void*)fn_8008DA38, &lbl_80239788);
}
