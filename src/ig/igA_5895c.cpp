// Engine unit .text 0x8005895C..0x800589A4: constructor of the igObject-derived
// class whose vtable is lbl_801FA810: stores the vtable and registers itself
// with the global named object (1 function).
#include "ig/ig_object.h"

extern "C" {
extern char lbl_801FA810[];
extern void* lbl_802337FC;
void fn_80058A78(void* self, void* name);
}

extern "C" void* fn_8005895C(void* self) {
    *(void**)self = (void*)lbl_801FA810;
    fn_80058A78(self, lbl_802337FC);
    return self;
}
