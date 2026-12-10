// Engine unit .text 0x80093860..0x800938B0: static initializer registering a
// global object (1 function).
// Reconstructed from the retail disassembly; every call's arguments were
// traced in the asm. Flags: cflags_engine in configure.py (GC/2.7).

#include "ig/ig_object.h"

extern "C" {
extern void* lbl_8023958C;
extern void* lbl_80239580;
void fn_800938B0();
void __register_global_object(void* object, void* dtor, void* table);
}

extern "C" void fn_80093860();

#pragma force_active on
__declspec(section ".ctors") static void* const ctor_ref = (void*)fn_80093860;
#pragma force_active off

extern "C" void fn_80093860() {
    lbl_8023958C = 0;
    __register_global_object(&lbl_8023958C, (void*)fn_800938B0, &lbl_80239580);
}
