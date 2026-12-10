// Engine unit .text 0x8008D9E8..0x8008DA38: static initializer of a global
// reference-counted object (1 function).
// Reconstructed from the retail disassembly. Flags: cflags_engine in
// configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern igObject* lbl_80239454;
extern void* lbl_80239448;
void fn_8008DA38(igObject*);
void __register_global_object(void*, void*, void*);
}

extern "C" void fn_8008D9E8();

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_8008D9E8;
#pragma force_active off

extern "C" void fn_8008D9E8() {
    lbl_80239454 = 0;
    __register_global_object(&lbl_80239454, (void*)fn_8008DA38, &lbl_80239448);
}
