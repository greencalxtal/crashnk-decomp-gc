//@ reference: fn_1_22FFCC
// lazy singleton registration: takes a reference-counted object from ${s1},
// initialises the singleton ${s2} through ${s3} when its state bit 2 is clear,
// registers ${s4} with it through ${s5}, then releases the object through
// ${s6} when the count in the low 23 bits is exhausted. The second copy of the
// object keeps the spill slot and the callee-saved register alive together.
#include "rel/twins.h"

extern "C" void* ${s1}(int);
extern "C" void ${s5}(void*, void*, void (*)());
extern "C" void ${s6}(void*);
extern "C" void ${s3}();
extern "C" void ${s4}();
extern "C" TwinSingleton* ${s2};

extern "C" void ${name}() {
    TwinRefCounted* object = (TwinRefCounted*)${s1}(0);
    TwinRefCounted* keep = object;
    TwinRefCounted*& slot = object;
    if (${s2} == 0 || (${s2}->state & 4) == 0) {
        ${s3}();
    }
    ${s5}(keep, ${s2}, ${s4});
    if (slot != 0) {
        slot->refs--;
        if ((slot->refs & 0x7FFFFF) == 0) {
            ${s6}(slot);
        }
    }
}
