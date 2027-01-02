// ig unit .text 0x8002C934-0x8002C968

#include "ig/ig_driver_db.h"
#include "ig/ig_vtable.h"

extern "C" void fn_8002C934(void* field, double value) {
    ((igObjectVt*)field)->v0x080(&value);
}
