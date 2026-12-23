// Engine unit .text 0x80140E28..0x80140E78 (fn_80140E28, 1 function): clears the global
// lbl_802425D4 and registers its destructor fn_80121874 with __register_global_object.
#include "ig/ig_twins.h"

extern "C" void* lbl_802425D4;
extern "C" char lbl_802425C8[];
extern "C" void fn_80121874();
extern "C" void __register_global_object(void* object, void* dtor, void* handle);

extern "C" void fn_80140E28() {
    lbl_802425D4 = 0;
    __register_global_object(&lbl_802425D4, (void*)fn_80121874, lbl_802425C8);
}
