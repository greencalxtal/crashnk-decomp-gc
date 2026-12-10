//@ reference: fn_1_1F2794
// release of a reference-counted object: takes the object from ${s1}(0),
// registers ${s3} with it through ${s4}, then drops the count in the low 23
// bits of +4 and destroys the object through ${s5} when nothing is left. The
// reference alias keeps the object in a stack slot across the registration
// call (7 more copies).
#include "rel/twins.h"
extern "C" void* ${s1}(int);
extern "C" void ${s4}(void* object, void* arg, void (*callback)());
extern "C" void ${s5}(void* object);
extern "C" u32 ${s2};
extern "C" void ${s3}();
extern "C" void ${name}() {
    TwinRefCounted* object = (TwinRefCounted*)${s1}(0);
    TwinRefCounted*& slot = object;
    ${s4}(slot, (void*)${s2}, ${s3});
    if (slot != 0) {
        slot->refs--;
        if ((slot->refs & 0x7FFFFF) == 0) {
            ${s5}(slot);
        }
    }
}
