//@ reference: fn_1_2761B8
// destructor helper with six null tests: loads the word at +8 and runs ${s1}
// on it when non-null, then calls ${s2} with (object, 0x10, 0xe) when the
// count (a short) is positive; returns the object. Variant of release_checks.
#include "rel/twins.h"
extern "C" void ${s1}(void*);
extern "C" void ${s2}(void*, s32, s32);
extern "C" void* ${name}(void* arg0, s32 arg1) {
    if (arg0 != 0) {
        if (arg0 != 0) {
            if (arg0 != 0) {
                if (arg0 != 0) {
                    if (arg0 != 0) {
                        if (arg0 != 0) {
                            void* member = *(void**)((char*)arg0 + 8);
                            if (member != 0) {
                                ${s1}(member);
                            }
                        }
                    }
                }
            }
        }
        if ((short)arg1 > 0) {
            ${s2}(arg0, 0x10, 0xe);
        }
    }
    return arg0;
}
