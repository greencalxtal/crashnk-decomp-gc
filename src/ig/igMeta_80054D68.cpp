// Engine unit .text 0x80054D68..0x80054DE8: dispatches on the field kind byte
// at +0x24 to one of three owner vtable slots (fn_80054D68).
#include "ig/ig_object.h"
#include "ig/ig_vtable.h"

extern "C" void fn_80054D68(void* self, void* obj) {
    switch (*(igS8*)((char*)self + 0x24)) {
    case 0:
        ((igObjectVt*)self)->v0x064(obj);
        return;
    case 3:
        ((igObjectVt*)self)->v0x068(obj);
        return;
    case 2:
        ((igObjectVt*)self)->v0x06C(obj);
        return;
    }
}
