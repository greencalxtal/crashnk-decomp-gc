// Engine unit .text 0x80062E38..0x80062E44: two-level indirection accessor.
#include "ig/ig_types.h"

extern "C" void* fn_80062E38(void* self) {
    return *(void**)(*(char**)((char*)self + 8) + 8);
}
