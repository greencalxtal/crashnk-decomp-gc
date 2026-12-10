//@ reference: fn_1_1E16C4
// instance check: returns the object when it is non-null and fn_8005A5AC
// accepts it against the class descriptor in lbl_80239380, null otherwise
// (4 more copies).
#include "rel/twins.h"
extern "C" void* ${s1};
extern "C" u8 ${s2}(void* object, void* descriptor);
extern "C" void* ${name}(void* object) {
    if (object != 0 && ${s2}(object, ${s1}) != 0) {
        return object;
    }
    return 0;
}
