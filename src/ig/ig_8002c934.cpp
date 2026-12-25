// ig unit .text 0x8002C934-0x8002C968

#include "ig/ig_driver_db.h"

typedef void (*SetFn)(void* self, const double* value);

extern "C" void fn_8002C934(void* field, double value) {
    (*(SetFn**)field)[0x80 / 4](field, &value);
}
