// Engine unit .text 0x80054D68..0x80054DE8: dispatches on the field kind byte
// at +0x24 to one of three owner vtable slots (fn_80054D68).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_80054D68(void* self) {
    switch (*(igS8*)((char*)self + 0x24)) {
    case 0:
        ((igObjectVt0*)self)->v0x064();
        return;
    case 3:
        ((igObjectVt0*)self)->v0x068();
        return;
    case 2:
        ((igObjectVt0*)self)->v0x06C();
        return;
    }
}
