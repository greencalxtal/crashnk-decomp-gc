// Engine unit .text 0x8005256C..0x800525D4: forwards a setter to the global
// object, with or without an argument (1 function).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" {
extern void* lbl_802334F8;
}

extern "C" void fn_8005256C(void* self, void* arg) {
    if (arg)
        ((igObjectVt2*)lbl_802334F8)->v0x064(self, arg);
    else
        ((igObjectVt*)lbl_802334F8)->v0x068(self);
}
