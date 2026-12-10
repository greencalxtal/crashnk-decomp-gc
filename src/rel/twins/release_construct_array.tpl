//@ reference: fn_1_25FD00
// destructor helper: constructs two 0x40-byte elements at the object with
// ${s2} (element destructor ${s1}), then frees it through ${s3} when the
// count (a short) is positive; returns the object
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${s2}(void*, void (*)(void*), unsigned long, unsigned long);
extern "C" void ${s3}(void*);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        ${s2}(arg0, ${s1}, 0x40, 2);
        if ((short)arg1 > 0) {
            ${s3}(arg0);
        }
    }
    return arg0;
}
