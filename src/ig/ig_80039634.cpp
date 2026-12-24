// ig unit .text 0x80039634-0x8003965C: forward the argument to fn_80039148 and return the word its pointer result points at.
#include "ig/ig_object.h"

extern "C" void* fn_80039148(void* a);

extern "C" void* fn_80039634(void* a) {
    void** p = (void**)fn_80039148(a);
    return *(void**)*p;
}
