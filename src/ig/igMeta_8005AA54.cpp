// Engine unit .text 0x8005AA54: vtable reset then container clear.
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_80058A5C(void*);

extern "C" void fn_8005AA54(void* self) {
    ((igObjectVt*)self)->v0x050(0);
    fn_80058A5C(self);
}
