//@ reference: fn_1_268FBC
// destructor helper: runs ${s1} on the object and its word at +4 when that
// word is non-null, then calls ${s2} with (object, 0xc, 0xe) when the count
// (a short) is positive; returns the object. Variant of release_checks (0x10).
#include "rel/twins.h"
extern "C" void ${s1}(void*, void*);
extern "C" void ${s2}(void*, s32, s32);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                void* member = *(void**)((char*)arg0 + 4);
                if (member != 0) {
                    ${s1}(arg0, member);
                }
            }
        }
        if ((short)arg1 > 0) {
            ${s2}(arg0, 0xc, 0xe);
        }
    }
    return arg0;
}
