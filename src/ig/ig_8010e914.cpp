// ig unit .text 0x8010E914-0x8010E978
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

struct ListOwner;

extern "C" {
igS32 fn_8005645C(void* meta, igS32 value);
void fn_80109E2C(ListOwner* self);
}

extern "C" void fn_8010E914(ListOwner* self) {
    void* meta = ((igObjectVt0*)self)->v0x04C();
    if (fn_8005645C(meta, 1) == 0)
        ((igObjectVt0*)self)->v0x0BC();
    fn_80109E2C(self);
}
