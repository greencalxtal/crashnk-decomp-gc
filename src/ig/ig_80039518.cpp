// ig unit .text 0x80039518-0x80039574: virtual call slot 0x60, then a callback on its result.
#include "ig/ig_object.h"

extern "C" void fn_80039518(void* self, void* a, void* b, void (*cb)(void*, void*), void* c) {
    void* r = ((void* (*)(void*, void*, igS32, void*))(*(void***)self)[0x60 / 4])(self, a, 1, b);
    cb(r, c);
}
